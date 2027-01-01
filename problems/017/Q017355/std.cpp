#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int tr[N][26], tot;
long long best[N];
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    while (n--)
    {
        string s;
        int w;
        cin >> s >> w;
        int u = 0, l = s.size();
        long long v = best[0];
        for (int i = 0; i < l; ++i)
        {
            int c = s[i] - 'a';
            if (!tr[u][c])
                break;
            u = tr[u][c];
            v = max(v, best[u] + 2 * (i + 1));
        }
        long long f = v + w - l;
        ans = max(ans, f);
        best[0] = max(best[0], f - l);
        u = 0;
        for (char ch : s)
        {
            int c = ch - 'a';
            if (!tr[u][c])
            {
                tr[u][c] = ++tot;
                best[tot] = f - l;
            }
            u = tr[u][c];
            best[u] = max(best[u], f - l);
        }
    }
    cout << ans;
}
