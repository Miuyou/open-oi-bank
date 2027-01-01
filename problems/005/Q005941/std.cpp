#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
bool st[N];
int p[N], tot;
void init(int n)
{
    for (int i = 2; i <= n; ++i)
        if (!st[i])
        {
            p[++tot] = i;
            if (i <= n / i)
                for (int j = i * i; j <= n; j += i)
                    st[j] = 1;
        }
}
long long countp(long long n, long long prime)
{
    long long t = 0;
    while (n)
    {
        n /= prime;
        t += n;
    }
    return t;
}
int main()
{
    int n;
    cin >> n;
    init(n);
    long long ans = 1;
    for (int i = 1; i <= tot; ++i)
        ans = ans * (countp(n, p[i]) / 2 + 1) % 998244353;
    cout << ans;
}
