#include <bits/stdc++.h>
using namespace std;
int tr[500005][2], out[500005], tot;
int main()
{
    int n, q;
    cin >> n >> q;
    while (n--)
    {
        string s;
        int x, p = 0;
        cin >> s >> x;
        if (s == "*")
            s.clear();
        for (int i = 0; i < (int)s.size(); ++i)
        {
            int c = s[i] - '0';
            if (!tr[p][c])
                tr[p][c] = ++tot;
            p = tr[p][c];
        }
        out[p] = x;
    }
    while (q--)
    {
        string s;
        cin >> s;
        int p = 0, ans = out[0];
        for (int i = 0; i < (int)s.size(); ++i)
        {
            int c = s[i] - '0';
            if (!tr[p][c])
                break;
            p = tr[p][c];
            if (out[p])
                ans = out[p];
        }
        cout << ans << '\n';
    }
}
