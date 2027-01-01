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
        cout << resolve(op, s) << "\n";
    }
}
