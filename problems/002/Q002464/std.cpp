#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int p[N];
long long w[N];
char op[N];
bool ok[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    ok[1] = true;
    long long ans = w[1];
    for (int i = 2; i <= n; ++i)
    {
        cin >> op[i] >> p[i];
        ok[i] = op[i] == 'V' || (op[i] == 'R' && ok[p[i]]);
        if (ok[i])
            ans += w[i];
    }
    for (int i = n; i > 1; --i)
    {
        if (op[i] == 'R')
            w[p[i]] += w[i];
    }
    int pos = 0;
    for (int i = 2; i <= n; ++i)
    {
        if (op[i] == 'C' && ok[p[i]] && w[i] > w[pos])
            pos = i;
    }
    cout << ans + w[pos] << ' ' << pos;
}
