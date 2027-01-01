#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
const long long inf = 1LL << 60;
char p[N], s[N];
long long f[N];
int main()
{
    int n, m;
    cin >> n >> m >> (p + 1) >> (s + 1);
    fill(f + 1, f + m + 1, -inf);
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> a;
        for (int j = m; j >= 1; --j)
        {
            if (s[i] != p[j])
                continue;
            long long t = max(f[j - 1], f[j]);
            if (t != -inf)
                f[j] = max(f[j], t + a);
        }
    }
    if (f[m] == -inf)
        cout << "NONE";
    else
        cout << f[m];
}
