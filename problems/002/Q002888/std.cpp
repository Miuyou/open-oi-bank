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
book a, d;
int main()
{
    string s;
    cin >> b >> m >> q >> s;
    int n = s.size();
    init(n);
    a.init(s);
    reverse(s.begin(), s.end());
    d.init(s);
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        int k = r - l + 1;
        long long h = (a.get(0, l - 1) * pw[k] + d.get(n - r, k)) % m;
        h = (h * pw[n - r] + a.get(r, n - r)) % m;
        printf("%lld\n", h);
    }
}
