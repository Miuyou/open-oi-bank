#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int a[N];
int main()
{
    int m, q, p = 0, k = 0;
    cin >> m >> q;
    for (int i = 1; i <= q; ++i)
    {
        char c;
        cin >> c;
        if (c == 'W')
        {
            a[p] = i;
            p = (p + 1) % m;
            if (k < m)
                k++;
        }
        else if (c == 'D')
        {
            if (k)
                k--;
        }
        else
        {
            int x;
            cin >> x;
            x--;
            int h = (p - k + m) % m;
            int d = (x - h + m) % m;
            if (d < k)
                printf("%d %d\n", a[x], d + 1);
            else
                puts("0 0");
        }
    }
}
