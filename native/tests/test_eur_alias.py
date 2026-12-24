"""Run from native via python3 -B -m unittest discover -s tests -p test_eur_alias.py."""
from unittest import TestCase
from eur_alias import aliases, definitions

def row(old,new,module='main'):
    return dict(old=old,new=new,module=module,addr='0x2000000',kind='function')

class Aliases(TestCase):
    def test_unique(self):
        a=aliases([row('func','Get'),row('same','same')])
        self.assertEqual(definitions('Get(x); GetMore();',a),['-DGet=func'])
        with self.assertRaises(ValueError):
            definitions('Get(func());',a)

    def test_unsafe(self):
        for second in [row('b','c'),row('c','b'),row('a','d'),
                       row('a','b','overlay(2)'),row('x','bad-name')]:
            with self.subTest(second=second),self.assertRaises(ValueError):
                aliases([row('a','b'),second])
