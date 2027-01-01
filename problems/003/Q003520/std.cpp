#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
const long long inf = 1LL << 60;
long long s[N], f[N];
int p[N], q[N], d[N];
long long val(int j)
{
    return f[j] + p[j + 1];
}
int main()
{
    int n;
    long long a, b;
    cin >> n >> a >> b;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i] >> p[i] >> q[i];
        s[i] += s[i - 1];
    }
    int l = 0, r = 0, j = 0;
    for (int i = 1; i <= n; ++i)
    {
        while (j < i && s[j] <= s[i] - a)
        {
            if (f[j] != inf)
            {
                while (l < r && val(d[r - 1]) >= val(j))
                    --r;
                d[r++] = j;
            }
            ++j;
        }
        while (l < r && s[d[l]] < s[i] - b)
            ++l;
        f[i] = l < r ? val(d[l]) + q[i] : inf;
    }
    if (f[n] == inf)
        cout << "Impossible";
    else
        cout << f[n];
}
