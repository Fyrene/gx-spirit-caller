# Test-only: spell out the unsigned conversions at the comparisons.
s/WORD(gOv002_Battle,0x70)==token/WORD(gOv002_Battle,0x70)==(u32)token/g
s/WORD(gOv002_Battle,0x24)!=id/WORD(gOv002_Battle,0x24)!=(u32)id/g
s/WORD(gOv002_Battle,0x24)==id/WORD(gOv002_Battle,0x24)==(u32)id/g
s/owner==WORD(data_ov002_022d016c,0xcec)/(u32)owner==WORD(data_ov002_022d016c,0xcec)/g
/^  if(.*;break;$/s/;break;$/;\n  break;/
/^case 0x1174:\|^case 0x130b:\|^ case 0x1522:/i\
 /* fall through */
