#include <bits/stdc++.h>
using namespace std;
const int N = 300010, mod = 998244353;
struct group
{
    int top, x[N];
    long long w[N], sum;
    void add(int v, long long z)
    {
        while (top && x[top] <= v)
        {
            sum = (sum - x[top] * w[top]) % mod;
            z = (z + w[top]) % mod;
            --top;
        }
        x[++top] = v;
        w[top] = z;
        sum = (sum + v * z) % mod;
    }
} a, b;
int main()
{
    int n;
    cin >> n;
    long long f = 1, s = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        a.add(x, f);
        b.add(-x, f);
        f = (a.sum + b.sum + s + 2LL * mod) % mod;
        s = (s + f) % mod;
    }
    cout << f;
}
