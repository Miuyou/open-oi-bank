#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = 400010;
int c[N], ch[M][26], cnt[M][2], tot;
bool on[N];
string s[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> c[i] >> s[i];
    long long ans = 0;
    while (q--)
    {
        int x;
        cin >> x;
        int u = 0, d = 0, g = c[x], v = on[x] ? -1 : 1;
        for (char a : s[x])
        {
            int j = a - 'a';
            if (!ch[u][j])
                ch[u][j] = ++tot;
            u = ch[u][j];
            ++d;
            ans += 1LL * v * (2 * d - 1) * cnt[u][1 - g];
            cnt[u][g] += v;
        }
        on[x] = !on[x];
        cout << ans << "\n";
    }
}
