#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
struct Node
{
    int son[3], pass, end;
} tr[N];
int root[N], tot;
int locate(int p, const string &s)
{
    for (char c : s)
        p = tr[p].son[c - 'a'];
    return p;
}
int copyNode(int p, int d)
{
    tr[++tot] = tr[p];
    tr[tot].pass += d;
    return tot;
}
int change(int p, const string &s, int d)
{
    int q = copyNode(p, d), rt = q;
    for (char c : s)
    {
        int x = c - 'a';
        int v = copyNode(tr[q].son[x], d);
        tr[q].son[x] = v;
        q = v;
    }
    tr[q].end += d;
    return rt;
}
int query(int p, int k, const string &s)
{
    if (tr[p].pass < k)
        return -1;
    int ans = 0;
    for (char c : s)
    {
        p = tr[p].son[c - 'a'];
        if (tr[p].pass < k)
            break;
        ++ans;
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
        cin >> op >> v;
        int p = root[v];
        if (op == 3)
        {
            int k;
            cin >> k >> s;
            cout << query(p, k, s) << "\n";
            root[i] = p;
        }
        else
        {
            cin >> s;
            if (op == 2 && !tr[locate(p, s)].end)
                root[i] = p;
            else
                root[i] = change(p, s, op == 1 ? 1 : -1);
        }
    }
}
