extern int poll_controller_and_keyboard_input();
extern int Delay();

recovered()
{
    while (!(poll_controller_and_keyboard_input() & 0xc0))
        Delay(10L);
}
