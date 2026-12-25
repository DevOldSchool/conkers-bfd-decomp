"""Guards of the proofs for padding our own C object does not end with, on synthetic objects."""
import hashlib
from pathlib import Path
import sys
import tempfile
import unittest
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parent))

from test_objdiff_padding import make_object, padding, PADDED, PLACED
from objdiff_padding import Refused
import objdiff_padding_runs as runs

BASE = 0x80082B20
STEPS = {'layouts': {}, 'sizes': {}, 'pins': {}, 'storage': {}}


def words_after(payload, count, size):
    body = payload + b''.join(word.to_bytes(4, 'big') for word in padding.probe_words(PADDED, count))
    return body + bytes(size - len(body))


class Case(unittest.TestCase):
    """A piece of twenty bytes and twelve zeros behind it."""

    def setUp(self):
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.root = Path(directory.name).resolve()
        self.directory = self.root / 'padding'
        self.directory.mkdir()
        self.image = PADDED + bytes(range(1, 17))
        self.source = 'src/done/game/game_2.c'
        (self.root / 'src/done/game/data').mkdir(parents=True)
        (self.root / self.source).write_text('int unit;')
        self.units = [
            {'key': 'piece', 'overlay': 'game', 'kind': 'external_payload', 'section': '.rodata', 'start': BASE,
             'end': BASE + 20, 'size': 20, 'source': self.source, 'owner': {'sources': [self.source]},
             'input_selector': '*game_2.o(.rodata)', 'base_path': 'linked.o', 'complete': True,
             'data_completion_verified': True, 'sha256': hashlib.sha256(PLACED).hexdigest()},
            {'key': 'open', 'overlay': 'game', 'kind': 'unassigned', 'section': '.rodata',
             'start': BASE + 20, 'end': BASE + 32, 'size': 12}]
        self.referenced = set()

    def recheck(self, proof, *following):
        """What report validation does with a recorded proof."""
        unit, piece = self.units[1], self.units[0]
        labels = [('D_80082B34', 0, 12)]
        candidate = padding.padding_object(unit['section'], bytes(12), labels)
        (self.root / 'candidate.o').write_bytes(candidate)
        source = proof['owner_source']
        spec = {**unit, 'padding_proof': proof, 'candidate_origin': 'object_padding', 'report_data_bytes': 12,
                'base_path': 'candidate.o', 'base_sha256': hashlib.sha256(candidate).hexdigest(),
                'target_path': 'candidate.o',
                'source_inputs': {source: hashlib.sha256((self.root / source).read_bytes()).hexdigest()}}
        item = {'base_path': 'candidate.o', 'metadata': {'progress_categories': [padding.category(proof)]}}
        padding.verify_recorded(spec, item, self.root, self.root,
                                {part['end']: part for part in (piece, *following)})


class PoolTests(Case):
    pool = 8  # Where the literals of the twenty bytes start.

    def setUp(self):
        super().setUp()
        self.fresh = self.linked = PADDED
        self.probed = None

    def prove(self):
        words = b''.join(word.to_bytes(4, 'big') for word in padding.probe_words(self.fresh, 4))
        probed = self.probed or self.fresh[:self.pool] + words + self.fresh[self.pool:]
        (self.root / 'linked.o').write_bytes(make_object(self.linked))

        def compile_unit(source, text, target, root):
            data = make_object(probed if '.constant.' in target.name else self.fresh)
            target.write_bytes(data)
            return data

        with patch.object(padding, 'compile_unit', compile_unit):
            return runs.prove(self.units, 1, BASE + 32, self.image, BASE, output=self.root, root=self.root,
                                directory=self.directory, steps=STEPS, ranges={},
                                referenced=self.referenced)

    def refuse(self, reason):
        with self.assertRaisesRegex(Refused, reason):
            self.prove()

    def test_proves_the_zeros_behind_a_literal(self):
        proof = self.prove()
        self.assertEqual((proof['group'], proof['bytes']), (runs.POOL, 12))
        self.assertEqual(proof['owner_source'], self.source)
        self.assertEqual(padding.category(proof), padding.POOL_CATEGORY)
        self.recheck(proof)
        # Validation repeats the pool test: a recorded hash alone is not enough.
        for change in ({'piece_offset': 4}, {'section': '.data'}, {'section_size': 48}):
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, 'does not belong|not the placed one'):
                self.recheck({**proof, **change})
        self.units[0]['data_completion_verified'] = False
        with self.assertRaisesRegex(ValueError, 'does not belong'):
            self.recheck(proof)
        self.units[0]['data_completion_verified'] = True
        (self.root / 'linked.o').write_bytes(make_object(b'\7' + PADDED[1:]))
        with self.assertRaisesRegex(ValueError, 'no longer holds'):
            self.recheck(proof)
        (self.root / 'linked.o').write_bytes(make_object(PADDED))
        following = {'start': BASE + 48, 'end': BASE + 64}
        with self.assertRaisesRegex(ValueError, 'next placement'):
            self.recheck(proof, following)
        self.recheck(proof, {**following, 'start': BASE + 32})
        stored = self.root / proof['probe']
        stored.write_bytes(make_object(PADDED + bytes(16)))
        with self.assertRaisesRegex(ValueError, 'changed object'):
            self.recheck(proof)
        with self.assertRaisesRegex(ValueError, 'no longer holds'):
            self.recheck({**proof, 'probe_sha256': hashlib.sha256(stored.read_bytes()).hexdigest()})

    def test_refuses_a_piece_that_ends_in_a_constant(self):
        # An unread zero constant could follow it: nothing in the ROM would show that.
        for self.pool in (20, 32):
            self.refuse('ends in a constant or string')

    def test_refuses_padding_of_our_own_inside_the_piece(self):
        # No pool at all: the end padding moves behind one more constant as a pool would.
        self.units[0].update(size=24, end=BASE + 24)
        self.units[1].update(start=BASE + 24, size=8)
        self.pool = 20
        self.refuse('ends in a constant or string')

    def test_validation_counts_the_zeros_in_a_row(self):
        piece = {**self.units[0], 'size': 24, 'end': BASE + 24}
        payload = PLACED[:12] + bytes(20)
        words = padding.probe_words(payload, 4)
        probed = payload[:4] + b''.join(word.to_bytes(4, 'big') for word in words) + payload[4:]
        proof = {'section': '.rodata', 'piece_offset': 0, 'section_size': 32, 'probe_words': words}
        data = make_object(payload)
        with self.assertRaisesRegex(Refused, 'more than alignment'):
            runs.same_pool_piece(piece, {**proof, 'bytes': 8}, data, make_object(probed), data)

    def test_refuses_a_constant_that_changes_more_than_the_place_of_the_pool(self):
        words = b''.join(word.to_bytes(4, 'big') for word in padding.probe_words(PADDED, 4))
        for self.probed in (PADDED, PADDED[:8] + words + PADDED[8:] + bytes(16),
                            b'\7' + PADDED[1:8] + words + PADDED[8:]):
            self.refuse('does not leave the section as it was')

    def test_refuses_declared_data_behind_the_piece(self):
        runs.only_alignment_behind(self.units[0], PADDED, 20)
        for payload in (PADDED + bytes(16), PLACED + bytes(11) + b'\1'):
            with self.assertRaisesRegex(Refused, 'more than alignment behind the piece'):
                runs.only_alignment_behind(self.units[0], payload, 20)

    def test_a_split_piece_may_have_its_next_reviewed_piece_behind_it(self):
        import split_game_rodata
        section, name = PLACED + bytes(4) + bytes(range(50, 74)), '.rodata.unit_0'
        piece = {**self.units[0], 'section': name}
        with patch.dict(split_game_rodata.LAYOUTS, {'game_2': (48, ((0, 20, name), (24, 24, '.rodata.unit_18')))}):
            runs.only_alignment_behind(piece, section, 20)
            with self.assertRaises(Refused):
                runs.only_alignment_behind(piece, section[:22] + b'\1' + section[23:], 20)

    def test_counts_the_zeros_the_piece_already_ends_with(self):
        self.fresh = self.linked = PLACED[:16] + bytes(16)
        self.image = PLACED[:16] + bytes(16) + bytes(range(1, 17))
        self.refuse('more than alignment')

    def test_refuses_an_unverified_or_foreign_piece(self):
        for change in ({'complete': False}, {'data_completion_verified': False}, {'source': None},
                       {'base_path': None}, {'source': 'src/game/game_2.c'},
                       {'source': 'src/done/game/data/game_data_2.c'}):
            kept = self.units[0]
            self.units[0] = {**kept, **change}
            with self.subTest(change=change):
                self.refuse('not linked from a verified C unit')
            self.units[0] = kept

    def test_refuses_initialized_data(self):
        self.units[0]['section'] = '.data'
        self.refuse('only .rodata')

    def test_refuses_a_referenced_nonzero_or_long_range(self):
        self.referenced = {BASE + 24}
        self.refuse('is referenced')
        self.referenced = set()
        self.image = PLACED + bytes(11) + b'\1' + bytes(16)
        self.refuse('ROM bytes of the range are not all zero')
        self.units[1].update(size=16, end=BASE + 36)
        self.refuse('not shorter than the alignment')

    def test_refuses_a_fresh_compile_unlike_the_linked_object(self):
        self.linked = b'\7' + PADDED[1:]
        self.refuse('does not reproduce')


class AssemblyTests(Case):
    text = '.section .data\n.word 1\n.balign 16\n/* end */\n'

    def setUp(self):
        super().setUp()
        for unit in self.units:
            unit['section'] = '.data'
        self.linked = make_object(PADDED, name='.data')
        (self.root / 'linked.o').write_bytes(self.linked)
        (self.root / 'src/done/game/game_2.s').write_text(self.text)
        self.units[0]['output'] = '.placed'
        self.placed = {'output': '.placed', 'start': BASE, 'size': 20, 'object': 'linked.o',
                       'sha256': self.units[0]['sha256'], 'input_selector': '*game_2.o(.rodata)',
                       'object_sha256': hashlib.sha256(self.linked).hexdigest()}
        self.probed = make_object(words_after(PLACED, 3, 32), name='.data')
        self.fresh = self.linked

    def prove(self):
        def assemble(source, target, root):
            data = self.probed if '.probe.' in source.name else self.fresh
            target.write_bytes(data)
            return data

        with patch.object(runs, 'assemble', assemble):
            return runs.prove(self.units, 1, BASE + 32, self.image, BASE, output=self.root, root=self.root,
                                directory=self.directory, steps=STEPS, referenced=self.referenced,
                              ranges={(self.placed['start'], self.placed['output']): self.placed})

    def refuse(self, reason):
        with self.assertRaisesRegex(Refused, reason):
            self.prove()

    def test_proves_the_aligned_tail_of_assembly_data(self):
        proof = self.prove()
        self.assertEqual((proof['group'], proof['bytes']), (runs.ASSEMBLY, 12))
        self.assertEqual(proof['owner_source'], 'src/done/game/game_2.s')
        self.assertEqual(padding.category(proof), padding.ASSEMBLY_CATEGORY)
        self.units[0]['complete'] = False  # An assembly unit has no completed C source.
        self.recheck_linked(proof)
        with self.assertRaises(OSError):  # No link manifest.
            self.recheck(proof)
        self.placed['object_sha256'] = '0' * 64
        with self.assertRaisesRegex(ValueError, 'not the linked one'):
            self.recheck_linked(proof)
        for change in ({'section_size': 48}, {'piece_size': 16}, {'owner_source': 'src/done/game/game_3.s'}):
            with self.subTest(change=change), self.assertRaises((ValueError, OSError)):
                self.recheck({**proof, **change})
        with self.assertRaisesRegex(ValueError, 'unknown padding group'):
            padding.category({'group': 'other'})

    def recheck_linked(self, proof):
        with patch.object(runs, 'linked_ranges',
                          return_value={(self.placed['start'], self.placed['output']): self.placed}):
            self.recheck(proof)

    def test_refuses_zeros_the_file_declares(self):
        self.probed = make_object(PADDED + bytes(16), name='.data')
        self.refuse('declares data in the tail')

    def test_refuses_another_object_or_range_than_the_link_took(self):
        self.fresh = make_object(PADDED, name='.data', text=bytes(4))
        self.refuse('does not reproduce the linked object')
        (self.root / 'linked.o').write_bytes(self.fresh)
        self.refuse('changed after the GAME data link')
        self.placed['size'] = 16
        self.refuse('not a verified range')

    def test_the_probe_goes_in_front_of_the_closing_alignment(self):
        probed = runs.probe_assembly('.text\nnop\n.balign 16\n.data\n.word 1\n  .balign 16\n', '.data', [2, 3])
        self.assertEqual(probed, '.text\nnop\n.balign 16\n.data\n.word 1\n'
                                 '.word 0x00000002\n.word 0x00000003\n  .balign 16\n')

    def test_refuses_a_section_the_alignment_does_not_close(self):
        for text, reason in (('.data\n.word 1\n', 'does not end with'),
                             ('.data\n.balign 16\n.word 0\n', 'does not end with'),
                             ('.data\n.balign 16\n.data\n.balign 16\n', 'does not have one'),
                             ('.text\nnop\n', 'does not have one')):
            with self.subTest(text=text), self.assertRaisesRegex(Refused, reason):
                runs.probe_assembly(text, '.data', [1])


if __name__ == '__main__':
    unittest.main()
