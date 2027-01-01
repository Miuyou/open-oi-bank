#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int b, m, q;
long long pw[N];
struct book
{
    long long h[N];
    void init(const string &s)
    {
        for (int i = 0; i < (int)s.size(); ++i)
            h[i + 1] = (h[i] * b + s[i] - 'a' + 1) % m;
    }
    long long get(int i, int k)
    {
        return (h[i + k] - h[i] * pw[k] % m + m) % m;
    }
};
void init(int n)
{
    pw[0] = 1 % m;
    for (int i = 1; i <= n; ++i)
        pw[i] = pw[i - 1] * b % m;
}
book a;
struct block
{
    long long h, p;
};
block join(block x, block y)
{
    return {(x.h * y.p + y.h) % m, x.p * y.p % m};
}
int main()
{
    string s;
    cin >> b >> m >> q >> s;
    init(s.size());
    a.init(s);
    while (q--)
    {
        int l, r;
        long long k;
        scanf("%d%d%lld", &l, &r, &k);
        int t = r - l + 1;
        block x = {a.get(l - 1, t), pw[t]}, ans = {0, 1 % m};
        for (; k; k >>= 1)
        {
            if (k & 1)
                ans = join(ans, x);
            x = join(x, x);
        }
        printf("%lld\n", ans.h);
    }
}
