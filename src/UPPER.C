/* Upper-cases a string in place, ASCII letters only. */
void far FUN_10038(char *s)
{
    int i;
    for (i = 0; s[i] != 0; i++)
        if (s[i] >= 'a' && s[i] <= 'z')
            s[i] += 'A' - 'a';
}
