#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], f[2][N], cnt[2];
void add(int g, int x)
{
    if (!f[g][x])
        ++cnt[g];
    ++f[g][x];
}
void move(int g, int x)
{
    --f[g][x];
    if (!f[g][x])
        --cnt[g];
    add(g ^ 1, x);
}
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        add(i > k, a[i]);
    }
    int best = n + 1, num = 0;
    for (int i = 1; i <= n; ++i)
    {
        int d = abs(cnt[0] - cnt[1]);
        if (d < best)
        {
            best = d;
            num = 1;
        }
        else if (d == best)
            ++num;
        if (i < n)
        {
            move(0, a[i]);
            move(1, a[(i + k - 1) % n + 1]);
        }
    }
    cout << best << " " << num;
}
