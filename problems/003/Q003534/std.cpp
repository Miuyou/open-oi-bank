#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
int a[200010], b[200010];
int main()
{
    int n, h;
    string s;
    cin >> n >> h >> s;
    for (int i = 0; i < n; ++i)
        if (s[i] == '?')
            scanf("%d%d", &a[i], &b[i]);
    vector<long long> f((n + 1) * (h + 1), inf);
    f[n * (h + 1)] = 0;
    for (int i = n - 1; i >= 0; --i)
        for (int j = 0; j <= h; ++j)
        {
            int p = i * (h + 1) + j, q = p + h + 1;
            if (s[i] != ')' && j < h)
                f[p] = min(f[p], a[i] + f[q + 1]);
            if (s[i] != '(' && j > 0)
                f[p] = min(f[p], b[i] + f[q - 1]);
        }
    if (f[0] == inf)
    {
        cout << -1;
        return 0;
    }
    cout << f[0] << "\n";
    int j = 0;
    for (int i = 0; i < n; ++i)
    {
        int p = i * (h + 1) + j;
        if (s[i] != ')' && j < h && f[p] == a[i] + f[p + h + 2])
            s[i] = '(', j++;
        else
            s[i] = ')', j--;
    }
    cout << s;
}
