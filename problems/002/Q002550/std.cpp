#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int a[N], l, r;
void push(char s, int x)
{
    if (s == 'L')
        a[++l] = x;
    else
        a[--r] = x;
}
int main()
{
    int m, q;
    cin >> m >> q;
    r = m + 1;
    while (q--)
    {
        char c, s;
        int x;
        cin >> c >> s;
        if (c == 'I')
        {
            cin >> x;
            if (l + 1 == r)
            {
                puts("-1");
                continue;
            }
            push(s, x);
        }
        else
        {
            if ((s == 'L' && !l) || (s == 'R' && r == m + 1))
            {
                puts("-1");
                continue;
            }
            x = s == 'L' ? a[l--] : a[r++];
            if (c == 'M')
                push(s == 'L' ? 'R' : 'L', x);
        }
        printf("%d\n", x);
    }
}
