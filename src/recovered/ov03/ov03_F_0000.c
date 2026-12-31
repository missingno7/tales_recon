extern int InitAV();
extern int game_run_adventure();
extern int shutdown_av();

recovered()
{
    InitAV();
    game_run_adventure();
    shutdown_av("");
}
