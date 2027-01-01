#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
const long long inf = 1LL << 60;
long long f[N], best[N];
int s[N], w[N];
int main()
{
    int n, m;
    long long d;
    cin >> n >> m >> d;
    fill(best, best + m, -inf);
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a >> w[i];
        s[i] = ((s[i - 1] + a) % m + m) % m;
        f[i] = f[i - 1];
        if (i < 2)
            continue;
        int j = i - 2;
        best[s[j]] = max(best[s[j]], f[j] + w[j + 1] + d * j);
        if (best[s[i]] != -inf)
            f[i] = max(f[i], best[s[i]] + w[i] - d * i);
    }
    cout << f[n];
}
