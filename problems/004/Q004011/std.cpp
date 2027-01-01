#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
using Best = pair<int, int>;
struct Node
{
    int son[3];
    Best best;
} tr[N];
int root[N], tot;
int copyNode(int p, Best v)
{
    tr[++tot] = tr[p];
    if (!tr[p].best.second || v < tr[p].best)
        tr[tot].best = v;
    return tot;
}
int insert(int p, const string &s, int id)
{
    Best v = {(int)s.size(), id};
    int q = copyNode(p, v), rt = q;
    for (char c : s)
    {
        int x = c - 'a';
        int t = copyNode(tr[q].son[x], v);
        tr[q].son[x] = t;
        q = t;
    }
    return rt;
}
Best query(int p, const string &s)
{
    if (!p)
        return {-1, 0};
    Best ans = {INT_MAX, 0};
    int n = s.size();
    for (int i = 0; i <= n && p; ++i)
    {
        auto [len, id] = tr[p].best;
        ans = min(ans, Best{len + n - 2 * i, id});
        if (i < n)
            p = tr[p].son[s[i] - 'a'];
    }
    return ans;
}
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, v;
        string s;
        cin >> op >> v >> s;
        if (op == 1)
            root[i] = insert(root[v], s, i);
        else
        {
            auto [cost, id] = query(root[v], s);
            cout << cost << " " << id << "\n";
            root[i] = root[v];
        }
    }
}
