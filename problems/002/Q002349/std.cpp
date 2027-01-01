#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1000000000000000000LL;
long long f[N];
int main()
{
    int n, c;
    bool flag = 0;
    cin >> n >> c;
    for (int j = 1; j <= c; ++j)
        f[j] = -inf;
    for (int i = 1; i <= n; ++i)
    {
        int w, v;
        cin >> w >> v;
        if (!w)
        {
            if (v > 0)
                flag = 1;
            continue;
        }
        for (int j = w; j <= c; ++j)
        {
            if (f[j - w] != -inf)
                f[j] = max(f[j], f[j - w] + v);
        }
    }
    if (f[c] == -inf)
        cout << "IMPOSSIBLE";
    else if (flag)
        cout << "UNBOUNDED";
    else
        cout << f[c];
}
