/* Mixed harness bindings. Unbound kinds are rejected by the native dispatch. */
extern int func_0202359c(void *),func_020240bc(void *),func_02024630(void *);
extern int func_02023a68(void *),func_020242d4(void *),func_02025678(void *);
extern const void *duel_command_ref(const void *);
static const PcScriptOps ops = {
    .update = { [1]=func_0202359c, [2]=func_020240bc, [3]=func_02024630 },
    .draw = { [1]=func_02023a68, [2]=func_020242d4, [3]=func_02025678 },
    .close = Script_Close, .start = Script_Start, .pause = func_0202142c,
    .reference = duel_command_ref
};
int Script_UpdateAll(Player *player) { return pc_update_scripts(player,&ops); }
int Script_DrawAll(Player *player) { return pc_draw_scripts(player,&ops); }
int duel_active_scripts(void) { return data_02194340.users; }
