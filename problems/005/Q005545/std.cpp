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

int main()
{
    cin >> n;
    build();
    int best = 0;
    for (int i = 1; i <= n; ++i)
        if (d[i])
        {
            int k = 0;
            for (int x = i; d[x]; x = p[x])
            {
                ++k;
                d[x] = 0;
            }
            best = max(best, k);
        }
    cout << n - r << " " << best;
}
