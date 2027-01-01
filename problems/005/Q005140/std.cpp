#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, mod = 998244353;
int a[N], st[N], n;
long long get()
{
    int top = 0;
    long long z = 0;
    for (int i = 1; i <= n + 1; ++i)
    {
        while (top && (i > n || a[st[top]] <= a[i]))
        {
            int p = st[top--];
            long long x = p - st[top], y = i - p;
            long long d = x * y * (x + y) / 2 % mod;
            z = (z + d * a[p]) % mod;
        }
        st[++top] = i;
    }
    return z;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = get();
    for (int i = 1; i <= n; ++i)
        a[i] = -a[i];
    cout << (ans + get() + 2 * mod) % mod;
}
