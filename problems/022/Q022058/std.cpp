#include <bits/stdc++.h>
using namespace std;
struct Node
{
    int go[26] = {}, fail = 0, cnt = 0;
};
vector<int> solve(const vector<string> &a, const string &t)
{
    vector<Node> tr(1);
    for (auto &s : a)
    {
        int u = 0;
        for (char c : s)
        {
            int j = c - 'a';
            if (!tr[u].go[j])
            {
                tr[u].go[j] = tr.size();
                tr.emplace_back();
            }
            u = tr[u].go[j];
        }
        ++tr[u].cnt;
    }
    queue<int> q;
    for (int v : tr[0].go)
        if (v)
            q.push(v);
    while (!q.empty())
    {
        int u = q.front(), f = tr[u].fail;
        q.pop();
        tr[u].cnt += tr[f].cnt;
        for (int i = 0; i < 26; ++i)
        {
            int v = tr[u].go[i];
            if (v)
            {
                tr[v].fail = tr[f].go[i];
                q.push(v);
            }
            else
                tr[u].go[i] = tr[f].go[i];
        }
    }
    int u = 0;
    vector<int> ans;
    for (char c : t)
    {
        u = tr[u].go[c - 'a'];
        ans.push_back(tr[u].cnt);
    }
    return ans;
}
int main()
{
    int n;
    cin >> n;
    vector<string> a(n);
    for (auto &s : a)
        cin >> s;
    string t;
    cin >> t;
    auto l = solve(a, t);
    for (auto &s : a)
        reverse(s.begin(), s.end());
    reverse(t.begin(), t.end());
    auto r = solve(a, t);
    reverse(r.begin(), r.end());
    long long ans = 0;
    for (int i = 1; i < int(t.size()); ++i)
        ans += 1LL * l[i - 1] * r[i];
    cout << ans;
}
