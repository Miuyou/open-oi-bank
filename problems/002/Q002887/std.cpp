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
int main()
{
    string s;
    cin >> b >> m >> q >> s;
    init(s.size());
    a.init(s);
    while (q--)
    {
        int x, y, k;
        scanf("%d%d%d", &x, &y, &k);
        --x;
        --y;
        int l = 0, r = k;
        while (l < r)
        {
            int t = (l + r + 1) / 2;
            if (a.get(x, t) == a.get(y, t))
                l = t;
            else
                r = t - 1;
        }
        int d = 0;
        while (d < l && s[x + d] == s[y + d])
            ++d;
        printf("%d %d\n", l, d);
    }
}
