void sleep_busy(unsigned int count)
{
    for (unsigned int i = 0; i < count * 10000000; i++)
    {
        __asm__ volatile("nop");
    }
}