#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, cnt = 0;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        char c;
        scanf(" [%c]", &c);
        if (c == ' ')
        {
            c = '.';
            ++cnt;
        }
        putchar(c);
    }
    printf("\n%d\n", cnt);
}
