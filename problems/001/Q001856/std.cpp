#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], v[N];
bool ok[N];
char op[N];
void calc(int x)
{
    if (!l[x])
    {
        v[x] = op[x] - '0';
        return;
    }
    calc(l[x]);
    if (r[x])
        calc(r[x]);
    int a = v[l[x]], b = v[r[x]];
    if (op[x] == 'N')
        v[x] = !a;
    if (op[x] == 'A')
        v[x] = a & b;
    if (op[x] == 'O')
        v[x] = a | b;
    if (op[x] == 'X')
        v[x] = a ^ b;
}
bool pass(char t, int a)
{
    if (t == 'A')
        return a == 1;
    if (t == 'O')
        return a == 0;
    return true;
}
void dfs(int x)
{
    if (l[x])
    {
        ok[l[x]] = ok[x] && pass(op[x], v[r[x]]);
        dfs(l[x]);
    }
    if (r[x])
    {
        ok[r[x]] = ok[x] && pass(op[x], v[l[x]]);
        dfs(r[x]);
    }
}
int main()
{
    int n, s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
        scanf(" %c%d%d", &op[i], &l[i], &r[i]);
    calc(s);
    ok[s] = true;
    dfs(s);
    for (int i = 1; i <= n; ++i)
        putchar('0' + (v[s] ^ ok[i]));
}
