"""Surface local ABI conflicts and late declarations without rewriting a starter."""
import re

import call_signatures
import candidate_syntax
import declaration_facts as facts


def arities(starter, names):
    tokens = [t.text for t in candidate_syntax.tokens(starter)]
    depth = 0
    for i, token in enumerate(tokens[:-1]):
        depth += (token == '{') - (token == '}')
        if not depth or token not in names or tokens[i + 1] != '(':
            continue
        level, count = 0, 0
        for j in range(i + 2, len(tokens)):
            value = tokens[j]
            if not level and value == ')':
                yield token, count + (j > i + 2)
                break
            count += value == ',' and not level
            level += (value in '([{') - (value in ')]}')


def result_reads(assembly, wanted):
    """Bounded straight-line evidence, never infer a return type from a read."""
    code = call_signatures.instructions(assembly.split('.section .rodata')[0]) or []
    for i, ins in enumerate(code):
        if ins.op != 'jal' or not ins.args or ins.args[0] not in wanted:
            continue
        live = {'$v0', '$fv0', '$f0'}
        for step, following in enumerate(code[i + 2:i + 10], 1):
            op, args = following.op, following.args
            if op.startswith(('jal', 'jr')) or not args:
                break
            # The shared parser leaves FP suffixes (including .lt.s) on operand one.
            if args[0].startswith('.'):
                parts = args[0].split(None, 1)
                if len(parts) == 2:
                    op += parts[0]
                    args = (parts[1], *args[1:])
            if op in ('mtc1', 'dmtc1'):
                sources, dest = args[:1], args[-1]
            elif (op in ('sw', 'sb', 'sh', 'sd', 'swc1', 'sdc1', 'mult', 'multu', 'div', 'divu')
                  or op.startswith(('b', 'c.'))):
                sources, dest = args, None
            else:
                sources, dest = args[1:], args[0]
            for reg in sorted(live):
                if any(reg in (a, a.partition('(')[2].rstrip(')')) for a in sources):
                    yield ins.args[0], reg, step
                    live.remove(reg)
            if op.startswith(('b', 'j')):
                break
            if dest is not None:
                live.discard(dest)
                if dest in ('$fv0', '$f0'):
                    live -= {'$fv0', '$f0'}


def review(source, symbol, assembly, starter, headers=''):
    slot = re.search(r'(?m)^[ \t]*#pragma\s+GLOBAL_ASM\("[^"]*/' + re.escape(symbol) + r'\.s"\)', source)
    if not slot:
        return []
    visible = headers + '\n' + source[:slot.start()]
    names = call_signatures.direct_callees(assembly)
    used = {t.text for t in candidate_syntax.tokens(starter)}
    notes, void = set(), set()
    counts = set(arities(starter, names))
    for pattern in (facts.FUNCTION_EVIDENCE, facts.OBJECT_EVIDENCE):
        seen = {m["symbol"] for m in facts.file_scope_matches(pattern, visible)}
        for match in facts.file_scope_matches(pattern, headers + '\n' + source):
            name = match['symbol']
            function = pattern is facts.FUNCTION_EVIDENCE
            if name not in (names if function else used):
                continue
            if function:
                args = match['args'].strip()
                if args and '...' not in args:
                    n = 0 if args == 'void' else len(facts.split_arguments(args))
                    for callee, got in counts:
                        if callee == name and got != n:
                            notes.add(f'{name} declares {n} arguments, starter passes {got}')
                if match['return'] == 'void':
                    void.add(name)
            if name in seen or not re.search(r'\b' + name + r'\b', source[slot.end():]):
                continue
            seen.add(name)
            decl = ' '.join(match[0].strip()[:-1].split())
            if not function and not decl.startswith('extern '):
                continue
            missing = sorted(t for t in set(re.findall(r'\b\w+\b', decl))
                             if re.search(r'\}\s*' + t + r'\s*;', source[slot.end():])
                             and not re.search(r'\b' + t + r'\b', visible))
            hint = ' (type declared later: ' + ', '.join(missing) + ')' if missing else ''
            notes.add('check declaration order: ' + decl + hint)
    for name, reg, step in result_reads(assembly, void):
        notes.add(f'{name} declared void, {reg} read {step} instruction(s) after delay slot')
    return sorted(notes)
