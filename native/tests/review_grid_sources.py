"""Audit the entire overlay 11 route, grid and person source deltas."""
from pathlib import Path

def check(unit,*changes):
    source=Path('../src/overlay011',unit+'.c').read_text()
    for before,after in changes:
        if source.count(before)!=1:
            raise ValueError((unit,before))
        source=source.replace(before,after)
    if source!=Path('pc',unit+'.c').read_text():
        raise ValueError(unit)

check('ov011_draw_people',('''    for (i = 0; i < PEOPLE; i++) {
        func_ov011_021d12bc(&people[i]);
    }''','''    /* EUR 021d12bc consists solely of BX LR (1e ff 2f e1).
     * Its loop over the slots has no observable effect. */'''))
check('ov011_path',('gOv011_RouteSections[index][point].x != -1 && point >= 0',
                    'point >= 0 && gOv011_RouteSections[index][point].x != -1'))
check('ov011_walk_grid',
      ('GridTile tile;', 'GridTile tile = {0};'),
      ('*(u32 *)&grid->tiles[grid->count] = *(u32 *)&tile;      /* as a word, to match */',
       'grid->tiles[grid->count] = tile;'),
      ('    if (finder->isFound) {','    (void)goal;\n    if (finder->isFound) {'),
      ('RouteNeighbour neighbour;', 'RouteNeighbour neighbour = {0};'),
      ('RouteNeighbours *list) {','RouteNeighbours *list) {\n    (void)finder;'),
      ('sizeof(RouteFinder), 4, 0','sizeof(RouteFinder), _Alignof(RouteFinder), 0'),
      ('*(short *)((char *)finder->search.route + index * 4)', 'finder->search.route[index].x'),
      ('*(short *)((char *)finder->search.route + index * 4 + 2)', 'finder->search.route[index].y'),
      ('''/* The object that removes gOv011_WalkGrid at the end, and the grid behind it. The original uses the
 * address of the first one here. */
extern struct {
    int chain[3];
    WalkGrid grid;
} data_ov011_021d4800;''','''/* The original destructor chain and this entry point share one grid. */
WalkGrid gOv011_WalkGrid;'''),
      ('GridTile *tiles = data_ov011_021d4800.grid.tiles;', 'GridTile *tiles = gOv011_WalkGrid.tiles;'),
      ('data_ov011_021d4800.grid.tiles = 0;', 'gOv011_WalkGrid.tiles = 0;'))
