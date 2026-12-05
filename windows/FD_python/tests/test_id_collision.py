"""Cached discovery-list ID rejection reconstructed from FD 0x4054C0."""
from copy import deepcopy
import unittest
from unittest.mock import patch
from FD_python import parameters
from FD_python.protocol import Protocol
from FD_python.tests.test_data import selected, FakeBus, fixture


class IdCollisionTests(unittest.TestCase):
    def test_occupied_vacant_and_selected_id_in_all_protocols(self):
        for protocol in Protocol:
            with self.subTest(protocol=protocol):
                current = selected(protocol)
                other = deepcopy(current)
                other.id = 2
                rows = [current, other]
                address = parameters.named(current.profile, ['ID']).address
                with self.assertRaisesRegex(ValueError, 'FD_DUPLICATE_ID'):
                    parameters.check_id_collision(protocol, current, address, 2, rows, 0)
                parameters.check_id_collision(protocol, current, address, 3, rows, 0)
                parameters.check_id_collision(protocol, current, address, 1, rows, 0)
                parameters.check_id_collision(protocol, current, address, 2, [], None)

    def test_only_selected_row_is_exempt_even_for_same_id(self):
        current = selected()
        other = deepcopy(current)
        address = parameters.named(current.profile, ['ID']).address
        for rows, index in [([current, other], 0), ([other, current], 1), ([current], None)]:
            with self.subTest(index=index, rows=len(rows)):
                with self.assertRaisesRegex(ValueError, 'FD_DUPLICATE_ID'):
                    parameters.check_id_collision(Protocol.SC, current, address, 1, rows, index)

    def test_cached_rows_are_not_filtered_by_protocol_or_identity(self):
        for protocol in Protocol:
            current = selected(protocol)
            other = selected(Protocol.PWM if protocol != Protocol.PWM else Protocol.MODBUS)
            other.id = 2
            address = parameters.named(current.profile, ['ID']).address
            with self.assertRaisesRegex(ValueError, 'FD_DUPLICATE_ID'):
                parameters.check_id_collision(protocol, current, address, 2, [current, other], 0)

    def test_modbus_fixed_address_and_sc_pwm_configured_address(self):
        for protocol in Protocol:
            current = deepcopy(selected(protocol))
            register = parameters.named(current.profile, ['ID'])
            register.address = 42
            expected = 10 if protocol == Protocol.MODBUS else 42
            rows = [current]
            with self.assertRaisesRegex(ValueError, 'FD_DUPLICATE_ID'):
                parameters.check_id_collision(protocol, current, expected, 1, rows, None)
            parameters.check_id_collision(protocol, current, 42 if protocol == Protocol.MODBUS else 10, 1, rows, None)
            register.name = 'Renamed'
            if protocol == Protocol.MODBUS:
                with self.assertRaisesRegex(ValueError, 'FD_DUPLICATE_ID'):
                    parameters.check_id_collision(protocol, current, 10, 1, rows, None)
            else:
                parameters.check_id_collision(protocol, current, 42, 1, rows, None)

    def test_original_low_byte_comparison_does_not_replace_write_validation(self):
        current = selected()
        address = parameters.named(current.profile, ['ID']).address
        with self.assertRaisesRegex(ValueError, 'FD_DUPLICATE_ID'):
            parameters.check_id_collision(Protocol.SC, current, address, 257, [current], None)
        with self.assertRaises(ValueError):
            parameters.write_plan(Protocol.SC, current, address, 257)

    def test_vacant_cached_id_still_fails_source_identity_read_without_writes(self):
        for protocol in Protocol:
            for reply in [OSError('scripted source read failed'), b'']:
                with self.subTest(protocol=protocol, reply=repr(reply)):
                    current = selected(protocol)
                    address = parameters.named(current.profile, ['ID']).address
                    bus = FakeBus(protocol, [reply])
                    parameters.check_id_collision(protocol, current, address, 2, [current], 0)
                    with self.assertRaises((OSError, ValueError)):
                        parameters.write_value(bus, current, address, 2)
                    self.assertEqual(bus.writes, [])
                    self.assertEqual(bus.timeout, 25)

    def test_vacant_id_reads_source_only_then_relocks_destination(self):
        for protocol in Protocol:
            with self.subTest(protocol=protocol):
                current = selected(protocol)
                address = parameters.named(current.profile, ['ID']).address
                reply = {Protocol.SC: bytes(current.identity), Protocol.PWM: bytes([49,0,25,0]), Protocol.MODBUS: bytes([0xd0,7,0xd0,7,0,0,0,0])}[protocol]
                bus = FakeBus(protocol, [reply])
                with patch.object(bus, 'read', wraps=bus.read) as read, patch.object(parameters.time, 'sleep'):
                    parameters.check_id_collision(protocol, current, address, 2, [current], 0)
                    parameters.write_value(bus, current, address, 2)
                read.assert_called_once_with(1, 0, 5 if protocol == Protocol.SC else 4)
                self.assertTrue(any(item[0:2] == (1, address) for item in bus.writes))
                if parameters.lock_address(protocol, current) is not None:
                    self.assertEqual(bus.writes[-1][0], 2)
                self.assertEqual(bus.timeout, 25)


    def test_parameter_mismatch_marker_only_classifies_complete_sc_modbus_identities(self):
        for protocol in Protocol:
            with self.subTest(protocol=protocol):
                current = selected(protocol)
                wrong = fixture(current, protocol)
                model_index = {Protocol.SC:3, Protocol.MODBUS:1, Protocol.PWM:0}[protocol]
                wrong.segments[0].values[model_index] += 1
                with self.assertRaises(ValueError) as failure:
                    parameters.import_plan(protocol, current, wrong)
                self.assertEqual(str(failure.exception).startswith('FD_PARAMETER_MISMATCH:'), protocol != Protocol.PWM)
                self.assertIn('does not match device', str(failure.exception))
                truncated = fixture(current, protocol)
                truncated.segments[0].values = truncated.segments[0].values[:1]
                with self.assertRaises(ValueError) as failure:
                    parameters.import_plan(protocol, current, truncated)
                self.assertNotIn('FD_PARAMETER_MISMATCH', str(failure.exception))
                if protocol != Protocol.PWM:
                    wrong_format = fixture(selected(Protocol.PWM), Protocol.PWM)
                    with self.assertRaises(ValueError) as failure:
                        parameters.import_plan(protocol, current, wrong_format)
                    self.assertNotIn('FD_PARAMETER_MISMATCH', str(failure.exception))


if __name__ == '__main__':
    unittest.main()
