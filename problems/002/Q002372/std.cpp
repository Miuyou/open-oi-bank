#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
const int mod = 1000000007;
const long long inf = 1LL << 60;
int c, g[N];
long long f[N];
void work(int w, int p)
{
    for (int j = w; j <= c; ++j)
    {
        if (f[j - w] == inf)
            continue;
        long long v = f[j - w] + p;
        if (v < f[j])
        {
            f[j] = v;
            g[j] = g[j - w];
        }
        else if (v == f[j])
            g[j] = (g[j] + g[j - w]) % mod;
    }
}
int main()
{
    int n;
    cin >> n >> c;
    fill(f + 1, f + c + 1, inf);
    g[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w, p;
        cin >> w >> p;
        work(w, p);
        work(2 * w, p + p / 2);
    }
    if (f[c] == inf)
        cout << "-1 0";
    else
        cout << f[c] << " " << g[c];
}
