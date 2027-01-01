#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
struct Node
{
    int son[3], pass, end;
} tr[N];
int root[N], tot;
int copyNode(int p)
{
    tr[++tot] = tr[p];
    ++tr[tot].pass;
    return tot;
}
int insert(int p, const string &s)
{
    int q = copyNode(p), rt = q;
    for (char c : s)
    {
        int x = c - 'a';
        int v = copyNode(tr[q].son[x]);
        tr[q].son[x] = v;
        q = v;
    }
    ++tr[q].end;
    return rt;
}
int query(int p, int q, const string &s)
{
    int ans = 0;
    for (char c : s)
    {
        ans += tr[q].end - tr[p].end;
        int x = c - 'a';
        p = tr[p].son[x];
        q = tr[q].son[x];
    }
    return ans + tr[q].pass - tr[p].pass;
}
int main()
{
    int n, q;
    cin >> n >> q;
    string s;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s;
        root[i] = insert(root[i - 1], s);
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r >> s;
        cout << query(root[l - 1], root[r], s) << "\n";
    }
}
