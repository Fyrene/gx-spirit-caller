"""Use the same native Player and Slot views for drawing and updating."""
def generate(main,once):
    post=(main/'func_020285bc.c').read_text()
    post=post[post.index('int func_02028754('):post.index('Entry *func_02028790(')]
    post=post.replace('SpriteList_Send','func_02005e20').replace('SpriteList_Clear','func_02005ca0')
    end=(main/'func_02021c28.c').read_text()
    return '''
extern void func_0208e890(void),func_02005e20(int),func_02005ca0(int);
extern int func_0202455c(void),func_02023a68(void *),func_020242d4(void *),func_02025678(void *);
'''+post+end
