// Overlay 2 configures the two OBJ banks by DS layer (4, 9).
// Overlay 0's choice widget queries them by drawing engine (1, 2).
// On ARM both calls in 0201e954 forward r0. Make that ABI explicit.
int gLayerSpriteMappings[2];
extern int func_0201e928(int engine);
extern int func_0201d5e8(int layer);

int func_0201e954(int engine) {
    return func_0201d5e8(func_0201e928(engine));
}
