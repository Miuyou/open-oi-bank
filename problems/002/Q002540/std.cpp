#include <bits/stdc++.h>
using namespace std;
int L, m, k;
string a[10], b[10];
using table = unordered_map<string, int>;
table searchfrom(string s, string *x, string *y, int lim)
{
    table d;
    queue<string> q;
    d[s] = 0;
    q.push(s);
    while (!q.empty())
    {
        string u = q.front();
        q.pop();
        int t = d[u];
        if (t == lim)
            continue;
        for (int i = 1; i <= m; ++i)
        {
            int len = x[i].size();
            if (int(u.size()) - len + int(y[i].size()) > L)
                continue;
            for (int j = 0; j + len <= int(u.size()); ++j)
            {
                if (u.compare(j, len, x[i]))
                    continue;
                string v = u.substr(0, j) + y[i] + u.substr(j + len);
                if (d.count(v))
                    continue;
                d[v] = t + 1;
                q.push(v);
            }
        }
    }
    return d;
}
int main()
{
    string s, t;
    cin >> L >> m >> k >> s >> t;
    for (int i = 1; i <= m; ++i)
        cin >> a[i] >> b[i];
    table p = searchfrom(s, a, b, k / 2), q = searchfrom(t, b, a, k - k / 2);
    int ans = k + 1;
    for (auto &[v, x] : p)
        if (q.count(v))
            ans = min(ans, x + q[v]);
    cout << (ans > k ? -1 : ans);
}
