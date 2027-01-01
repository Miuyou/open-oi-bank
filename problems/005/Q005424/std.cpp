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

long long w[N];
int main()
{
    cin >> n;
    build();
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        if (d[i])
        {
            long long t = 0;
            for (int x = i; d[x]; x = p[x])
            {
                d[x] = 0;
                t += w[x];
            }
            int x = i;
            do
            {
                w[x] = t;
                x = p[x];
            } while (x != i);
        }
    for (int i = r; i; --i)
        w[q[i]] += w[p[q[i]]];
    for (int i = 1; i <= n; ++i)
        printf("%lld ", w[i]);
}
