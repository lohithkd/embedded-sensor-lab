import unittest
from battery import soc,validate,assess
class BatteryTests(unittest.TestCase):
    def test_soc(self):
        self.assertEqual(soc(4.2),100)
        self.assertEqual(soc(3.2),0)
    def test_invalid(self):
        with self.assertRaises(ValueError): validate(dict(voltage=float('nan'),current=0,temperature=25))
    def test_alert(self):
        self.assertIn('high temperature',assess(dict(voltage=4,current=.1,temperature=49),[])['alerts'])
    def test_ml_untrained(self):
        self.assertIsNone(assess(dict(voltage=4,current=.1,temperature=25),[])['score'])
if __name__=='__main__': unittest.main()
