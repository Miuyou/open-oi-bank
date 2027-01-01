#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int z[N * 2], head[N], nxt[N], pre[N], suc[N], last[N];

int main()
{
    string s, p, b;
    cin >> s >> p >> b;
    int n = s.size(), m = p.size();
    string w = p + "#" + s;
    int len = w.size(), l = 0, r = -1;
    for (int j = 1; j < len; ++j)
    {
        if (j <= r)
            z[j] = min(z[j - l], r - j + 1);
        while (j + z[j] < len && w[z[j]] == w[j + z[j]])
            ++z[j];
        if (j + z[j] - 1 > r)
        {
            l = j;
            r = j + z[j] - 1;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        int f = z[m + i];
        nxt[i] = head[f];
        head[f] = i;
        pre[i] = i - 1;
        suc[i] = i + 1;
        last[i] = (b[i - 1] == '1' ? i : last[i - 1]);
    }
    int need = 1, ans = 0;
    for (int k = 1; k <= m; ++k)
    {
        for (int x = head[k - 1]; x; x = nxt[x])
        {
            int a = pre[x], c = suc[x];
            suc[a] = c;
            pre[c] = a;
            int t = last[c - 1];
            if (t > 0 && t >= a)
                need = max(need, a == 0 ? n + m : t - a + 1);
        }
        if (k >= need)
            ++ans;
    }
    cout << ans;
}
