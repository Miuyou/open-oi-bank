#include <bits/stdc++.h>
using namespace std;
char a[1000010];
int main()
{
    int n, l = 0, bad = 0;
    string s;
    cin >> n >> s;
    int r = n + 1;
    for (char c : s)
    {
        if (c == '<')
        {
            if (l)
                a[--r] = a[l--];
            else
                ++bad;
        }
        else if (c == '>')
        {
            if (r <= n)
                a[++l] = a[r++];
            else
                ++bad;
        }
        else if (c == '-')
        {
            if (l)
                --l;
            else
                ++bad;
        }
        else if (l + 1 < r)
            a[++l] = c;
        else
            ++bad;
    }
    for (int i = 1; i <= l; ++i)
        putchar(a[i]);
    putchar('|');
    for (int i = r; i <= n; ++i)
        putchar(a[i]);
    printf("\n%d", bad);
}
