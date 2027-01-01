#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int fa[N], len[N], cwd = 1;
map<string, int> child[N];
void build(int n)
{
    fa[1] = 1;
    for (int i = 2; i <= n; ++i)
    {
        string s;
        cin >> fa[i] >> s;
        child[fa[i]][s] = i;
        len[i] = s.size();
    }
}
int resolve(char op, const string &path)
{
    int x = cwd;
    string part;
    stringstream in(path);
    while (getline(in, part, '/'))
    {
        if (part == ".")
            continue;
        if (part == "..")
        {
            x = fa[x];
            continue;
        }
        auto it = child[x].find(part);
        if (it == child[x].end())
            return 0;
        x = it->second;
    }
    if (op == 'C')
        cwd = x;
    return x;
}
long long c[N], sub[N], f[N];
int main()
{
    int n, q;
    cin >> n >> q;
    build(n);
    while (q--)
    {
        char op;
        string s;
        cin >> op >> s;
        int x = resolve(op, s);
        if (x && op == 'R')
            ++c[x];
    }
    for (int i = n; i >= 1; --i)
    {
        sub[i] += c[i];
        if (i == 1)
            break;
        sub[fa[i]] += sub[i];
        f[1] += sub[i] * (len[i] + 1);
    }
    long long t = sub[1], ans = f[1] - t + 2 * c[1];
    int pos = 1;
    for (int i = 2; i <= n; ++i)
    {
        f[i] = f[fa[i]] - sub[i] * (len[i] + 1) + 3 * (t - sub[i]);
        long long v = f[i] - t + 2 * c[i];
        if (v < ans)
        {
            ans = v;
            pos = i;
        }
    }
    cout << ans << " " << pos;
}
