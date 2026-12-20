"""Regression checks for the historical replay, dispatch guards and ABI hints."""
from pathlib import Path
import sys
import tempfile
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / 'scripts'))
import call_review
import candidate_tables as tables
import historical_benchmark as benchmark


class ReviewTests(unittest.TestCase):
    slot = '#pragma GLOBAL_ASM("asm/nonmatchings/game_A/test.s")\n'

    def test_read_and_clobber(self):
        asm = 'jal foo\nnop\nlw $t1, 8($v0)\n'
        source = 'void foo(void);\n' + self.slot
        self.assertIn('$v0 read', call_review.review(source, 'test', asm, '')[0])
        for barrier in ('move $v0, $a0', 'jal bar', 'b end'):
            self.assertFalse(call_review.review(source, 'test', asm.replace('lw', barrier + '\nlw'), ''))

    def test_late_pointer_and_nested_arity(self):
        source = self.slot + 'typedef struct { s32 x; } Late;\nLate *foo(int a);\n'
        notes = call_review.review(source, 'test', 'jal foo\nnop', 'void test(void) { foo(g(1,2), 3); }')
        self.assertIn('type declared later: Late', notes[0])
        self.assertIn('passes 2', notes[1])
        self.assertFalse(call_review.review(self.slot + '#if 0\nvoid foo(void);\n#endif\n',
                                            'test', 'jal foo\nnop', 'void test(void) { foo(42); }'))


class GuardTests(unittest.TestCase):
    def test_duplicate_delay_guard(self):
        words = [0x45020003, 0x2f210042, 0, 0x2f210042, 0]
        edges = [16, None, None, None, None]
        self.assertTrue(tables.guarded_entry(words, edges, 0, 3, 4))
        words[1] += 1
        self.assertFalse(tables.guarded_entry(words, edges, 0, 3, 4))

    def test_shift_carried_only_on_proven_edges(self):
        words = [0x14200006, 0x0002c880, 0, 0, 0, 0x10000010, 0, 0x2841002b,
                 0x14200005, 0x24010050, 0, 0, 0x10000010, 0, 0x2c41002b]
        edges = [tables.direct_target(w, 4*i) for i, w in enumerate(words)]
        valid = lambda: tables.guarded_shift_path(words, edges, 0, 1, 14, 19)
        self.assertTrue(valid())
        edges[2] = 13 * 4
        self.assertFalse(valid())
        edges[2] = None
        words[9] = 0x24190050
        self.assertFalse(valid())


class BenchmarkTests(unittest.TestCase):
    def test_allocation(self):
        pool = [dict(id=str(i), source=str(i), size=24, calls=0, branches=0,
                     switches=(), state='matched') for i in range(4)]
        draw = benchmark.allocate(pool, 1, [(24, 28, 2, 'matched')])
        self.assertEqual(draw, benchmark.allocate(pool, 1, [(24, 28, 2, 'matched')]))
        self.assertEqual(4, len({r['source'] for r in draw}))
        self.assertFalse(any('state' in r for r in draw))
        with self.assertRaises(ValueError):
            benchmark.allocate(pool[:3], 1, [(24, 28, 2, 'matched')])

    def test_verified_only(self):
        rows = [dict(id='foo', arm='A'), dict(id='bar', arm='B')]
        with tempfile.TemporaryDirectory() as folder:
            log = Path(folder) / 'batch'
            finish = Path(folder) / 'finish'
            rules = Path(folder) / 'rules'
            rules.write_text('functions with C bodies (bytes matched): 1\n')
            finish.write_text('foo: CURRENT (0)\nAGENT_ACTION: STOP_MATCHED\nattempt-record: build/foo\n')
            records = dict(targets=dict(foo='matched', bar='blocked'), seconds=dict(A=900, B=120),
                           finish=dict(foo=finish), rules=dict(foo=rules),
                           batches=dict(A=[dict(log=log, ids=['foo'], returncode=0)], B=[]))
            for summary in ('(incremental): foo', '(clean): bar', '(clean): foo bar'):
                log.write_text(f'Verified batch {summary}\nAGENT_ACTION: BATCH_COMPLETE\n')
                with self.assertRaises(ValueError):
                    benchmark.summarize(rows, records)
            log.write_text('Verified batch (clean): foo\nAGENT_ACTION: BATCH_COMPLETE\n')
            self.assertEqual(4, benchmark.summarize(rows, records)['A']['per_hour'])
            rules.write_text('source.c:1: foo: R2 [match] extern\nfunctions with C bodies (bytes matched): 1\n')
            result = benchmark.summarize(rows, records)['A']
            self.assertEqual((1, 0, ['foo']), (result['batch_verified'], result['verified'], result['match_pending']))
            finish.write_text('other: CURRENT (0)\nfoo\nAGENT_ACTION: STOP_MATCHED\n')
            with self.assertRaises(ValueError):
                benchmark.summarize(rows, records)
            records['batches']['A'].clear()
            with self.assertRaises(ValueError):
                benchmark.summarize(rows, records)
