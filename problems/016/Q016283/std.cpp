#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 16;
int a[N + 1][17];
struct node
{
    int id;
    long long sum;
} t[N * 2];
void pull(int p, int j)
{
    auto [x, s] = t[p * 2];
    auto [y, v] = t[p * 2 + 1];
    if (a[x][j] >= a[y][j])
        t[p] = {x, s + a[y][j]};
    else
        t[p] = {y, v + a[x][j]};
}
int main()
{
    int k, q;
    cin >> k >> q;
    int n = 1 << k;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= k; ++j)
            cin >> a[i][j];
        t[n + i - 1] = {i, 0};
    }
    for (int j = 1; j <= k; ++j)
    {
        int l = n >> j;
        for (int p = l; p < l * 2; ++p)
            pull(p, j);
    }
    while (q--)
    {
        int i, j, x;
        cin >> i >> j >> x;
        a[i][j] = x;
        int p = n + i - 1;
        for (int h = 1; h <= k; ++h)
        {
            p /= 2;
            pull(p, h);
        }
        cout << t[1].id << " " << t[1].sum << "\n";
    }
}
