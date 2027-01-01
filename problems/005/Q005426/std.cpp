#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, p[N], d[N], q[N], r;
void build()
{
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        ++d[p[i]];
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q[++r] = i;
    for (int i = 1; i <= r; ++i)
    {
        int x = p[q[i]];
        if (!--d[x])
            q[++r] = x;
    }
}

int a[N], b[N], len[N];
int main()
{
    cin >> n;
    build();
    for (int i = 1; i <= n; ++i)
        if (d[i])
        {
            int t = 0;
            for (int x = i; d[x]; x = p[x])
            {
                ++t;
                d[x] = 0;
            }
            int x = i;
            do
            {
                a[x] = x;
                len[x] = t;
                x = p[x];
            } while (x != i);
        }
    for (int i = r; i; --i)
    {
        int x = q[i];
        a[x] = a[p[x]];
        b[x] = b[p[x]] + 1;
        len[x] = len[p[x]];
    }
    for (int i = 1; i <= n; ++i)
        printf("%d %d %d\n", a[i], b[i], len[i]);
}
