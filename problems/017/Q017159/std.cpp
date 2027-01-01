#include <bits/stdc++.h>
using namespace std;
const int N = 5010, mod = 1000000007;
struct node
{
    int f, s;
} a[2][N][2];
void add(node &x, node y, int d)
{
    x.f = (x.f + y.f) % mod;
    x.s = (x.s + y.s + 1LL * d * y.f) % mod;
}
int main()
{
    int n, k;
    cin >> n >> k;
    a[0][0][0].f = 1;
    for (int i = 1; i <= n; ++i)
    {
        int v, t = i % 2;
        cin >> v;
        for (int j = 0; j <= k; ++j)
            a[t][j][0] = a[t][j][1] = {0, 0};
        for (int j = 0; j <= k; ++j)
        {
            int x = min(k, j + v);
            add(a[t][j][0], a[1 - t][j][0], 0);
            add(a[t][j][0], a[1 - t][j][1], 0);
            add(a[t][x][1], a[1 - t][j][0], j < k && x == k ? i : 0);
        }
    }
    cout << (a[n % 2][k][0].s + a[n % 2][k][1].s) % mod;
}
