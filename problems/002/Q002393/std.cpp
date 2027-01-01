#include <bits/stdc++.h>
using namespace std;
const int N = 4010;
const int inf = 1000000000;
int f[N];
int main()
{
    int n, m, p;
    cin >> n >> m >> p;
    fill(f, f + m + 1, inf);
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        int last = inf;
        for (int j = 1; j <= m; ++j)
        {
            int t = f[j];
            if (i == 1 && j == 1)
                f[j] = s[0] - '0';
            else
                f[j] = min({f[j], f[j - 1], last + p}) + s[j - 1] - '0';
            last = t;
        }
    }
    cout << f[m];
}
