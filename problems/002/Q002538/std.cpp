#include <bits/stdc++.h>
using namespace std;
int n;
queue<string> q[2];
unordered_map<string, int> d[2];
int extend(int k)
{
    int ans = INT_MAX;
    for (int t = q[k].size(); t; --t)
    {
        string s = q[k].front();
        q[k].pop();
        int x = d[k][s];
        for (int i = 0; i < n; ++i)
        {
            int j = (i + 1) % n;
            if (s[i] == s[j])
                continue;
            swap(s[i], s[j]);
            if (!d[k].count(s))
            {
                d[k][s] = x + 1;
                q[k].push(s);
                if (d[k ^ 1].count(s))
                    ans = min(ans, x + 1 + d[k ^ 1][s]);
            }
            swap(s[i], s[j]);
        }
    }
    return ans;
}
int main()
{
    string s, t;
    cin >> n >> s >> t;
    if (s == t)
    {
        cout << 0;
        return 0;
    }
    if (!is_permutation(s.begin(), s.end(), t.begin()))
    {
        cout << -1;
        return 0;
    }
    d[0][s] = d[1][t] = 0;
    q[0].push(s);
    q[1].push(t);
    int k = 0;
    while (!q[0].empty() && !q[1].empty())
    {
        int x = extend(k);
        if (x != INT_MAX)
        {
            cout << x;
            return 0;
        }
        k ^= 1;
    }
    cout << -1;
}
