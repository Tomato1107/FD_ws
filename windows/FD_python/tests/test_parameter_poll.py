import copy
import unittest
from FD_python import parameters
from FD_python.catalog import Register
from FD_python.protocol import Protocol
from FD_python.tests.test_data import FakeBus,selected


def poll_device(protocol):
    d=selected(protocol)
    names=['INFO','EPROM','SRAM','RONLY','DEFAULT'] if protocol == Protocol.MODBUS else ['EPROM1','SRAM1','EPROM','SRAM','DEFAULT']
    d.profile=copy.deepcopy(d.profile)
    d.profile.registers=[Register(i*10,region,1,None,-1,region,'rw',None,None) for i,region in enumerate(names)]
    d.profile.registers.reverse()
    return d,names


class ParameterPollTests(unittest.TestCase):
    def test_original_region_order_continues_after_failure_for_each_protocol(self):
        for protocol in Protocol:
            with self.subTest(protocol=protocol):
                d,names=poll_device(protocol)
                replies=[bytes([i+1])*parameters.unit(protocol) if i!=1 else TimeoutError('timeout') for i in range(5)]
                bus=FakeBus(protocol,replies); calls=[]
                original=bus.read
                def read(device_id,address,count):
                    calls.append(address)
                    return original(device_id,address,count)
                bus.read=read
                result=parameters.read_poll(bus,d)
                self.assertEqual(calls,[0,10,20,30,40])
                self.assertTrue(result.any_success)
                self.assertEqual(result.failures,[(names[1],'timeout')])
                self.assertEqual(set(dict(result.values)),{0,20,30,40})

    def test_default_only_sc_pwm_success_is_retained_without_success_gate(self):
        for protocol in [Protocol.SC,Protocol.PWM]:
            d,_=poll_device(protocol)
            bus=FakeBus(protocol,[TimeoutError('timeout') for _ in range(4)]+[b'\x2a'])
            result=parameters.read_poll(bus,d)
            self.assertFalse(result.any_success)
            self.assertEqual(result.values,[(40,42)])
            self.assertEqual(len(result.failures),4)

    def test_default_only_modbus_counts_as_success_and_decode_is_little_endian(self):
        d,_=poll_device(Protocol.MODBUS)
        bus=FakeBus(Protocol.MODBUS,[TimeoutError('timeout') for _ in range(4)]+[b'\x34\x12'])
        result=parameters.read_poll(bus,d)
        self.assertTrue(result.any_success)
        self.assertEqual(result.values,[(40,0x1234)])

    def test_all_failures_keep_values_unknown_and_short_region_is_failure(self):
        d,_=poll_device(Protocol.SC)
        bus=FakeBus(Protocol.SC,[b'']+[TimeoutError('timeout') for _ in range(4)])
        result=parameters.read_poll(bus,d)
        self.assertFalse(result.any_success)
        self.assertEqual(result.values,[])
        self.assertEqual(len(result.failures),5)
        self.assertIn('Incomplete',result.failures[0][1])

    def test_ack_update_requires_successfully_read_region_and_strict_read_still_fails(self):
        d,_=poll_device(Protocol.SC)
        d.profile.registers[-1].name='Ack Level'
        bus=FakeBus(Protocol.SC,[TimeoutError('timeout')]+[b'\x01']*4)
        parameters.read_poll(bus,d)
        self.assertFalse(hasattr(bus,'response'))
        bus=FakeBus(Protocol.SC,[b'\x01']*5)
        parameters.read_poll(bus,d)
        self.assertTrue(bus.response)
        bus=FakeBus(Protocol.SC,[TimeoutError('timeout')])
        with self.assertRaises(TimeoutError): parameters.read_all(bus,d)


if __name__=='__main__': unittest.main()
