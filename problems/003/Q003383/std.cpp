#include <bits/stdc++.h>
using namespace std;
const int N = 59049;
const long long inf = 1LL << 60;
long long f[N];
int d[10], p[11];
char a[15];
int main()
{
    int n, m, goal = 0;
    cin >> n >> m;
    p[0] = 1;
    for (int j = 0; j < m; ++j)
    {
        cin >> d[j];
        p[j + 1] = 3 * p[j];
        goal += d[j] * p[j];
    }
    fill(f + 1, f + p[m], inf);
    for (int i = 1; i <= n; ++i)
    {
        int c;
        cin >> c >> a;
        for (int s = goal; s >= 0; --s)
        {
            if (f[s] == inf)
                continue;
            int t = s;
            for (int j = 0; j < m; ++j)
                if (a[j] == '1' && s / p[j] % 3 < d[j])
                    t += p[j];
            f[t] = min(f[t], f[s] + c);
        }
    }
    if (f[goal] == inf)
        cout << -1;
    else
        cout << f[goal];
}
