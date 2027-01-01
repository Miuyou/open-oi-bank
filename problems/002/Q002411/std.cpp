#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
const int mod = 1000000007;
int d[N];
void add(int l, int r, int x)
{
    d[l] = (d[l] + x) % mod;
    d[r + 1] = (d[r + 1] - x + mod) % mod;
}
int main()
{
    int n, f = 0;
    cin >> n;
    add(1, 1, 1);
    for (int i = 1; i < n; ++i)
    {
        int l, r, p, q;
        cin >> l >> r >> p >> q;
        f = (f + d[i]) % mod;
        if (l > p)
        {
            swap(l, p);
            swap(r, q);
        }
        if (r >= p)
            add(l, max(r, q), f);
        else
        {
            add(l, r, f);
            add(p, q, f);
        }
    }
    cout << (f + d[n]) % mod;
}
