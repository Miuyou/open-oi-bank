#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
const int mod = 1000000007;
struct Node
{
    long long w = -inf;
    int c = 0;
};
void add(Node &a, Node b, int x)
{
    if (b.w == -inf)
        return;
    b.w += x;
    if (a.w < b.w)
        a = b;
    else if (a.w == b.w)
        a.c = (a.c + b.c) % mod;
}
int main()
{
    int n;
    cin >> n;
    Node f[5], g[5];
    while (n--)
    {
        int c, w;
        cin >> c >> w;
        copy(f, f + 5, g);
        if (c == 0)
        {
            add(g[0], {0, 1}, w);
            add(g[0], f[1], w);
            add(g[4], f[3], w);
        }
        else if (c == 1)
        {
            add(g[1], f[0], w);
            add(g[3], f[2], w);
            add(g[3], f[4], w);
        }
        else
        {
            add(g[2], f[0], w);
            add(g[2], f[2], w);
        }
        copy(g, g + 5, f);
    }
    if (f[3].w == -inf)
        cout << "NONE 0";
    else
        cout << f[3].w << " " << f[3].c;
}
