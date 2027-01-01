#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, a[N];
long long s[N], u[N];
void add(int i, long long d)
{
    for (int j = i; j <= n; j += j & -j)
    {
        s[j] += d;
        u[j] += d * i;
    }
}
long long sum(long long t[], int i)
{
    long long v = 0;
    for (; i; i -= i & -i)
        v += t[i];
    return v;
}
int kth(long long k)
{
    int x = 0;
    for (int d = 1 << 17; d; d >>= 1)
    {
        int y = x + d;
        if (y <= n && s[y] < k)
        {
            x = y;
            k -= s[y];
        }
    }
    return x + 1;
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        add(i, a[i]);
    }
    while (q--)
    {
        int op, l, r;
        cin >> op >> l >> r;
        if (op == 1)
        {
            add(l, r - a[l]);
            a[l] = r;
            continue;
        }
        long long x = sum(s, l - 1), y = sum(s, r);
        if (x == y)
        {
            cout << l << " 0\n";
            continue;
        }
        int p = kth(x + (y - x + 1) / 2);
        long long z = sum(s, p);
        long long left = p * (z - x) - sum(u, p) + sum(u, l - 1);
        long long right = sum(u, r) - sum(u, p) - p * (y - z);
        cout << p << " " << left + right << "\n";
    }
}
