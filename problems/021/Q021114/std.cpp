#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Tape
{
    long long a, b;
} t[N];
string s[N];
int n;
long long x[N], y[N];
bool cmp(Tape p, Tape r)
{
    return p.a * r.b < r.a * p.b;
}
long long cost(Tape p, Tape r)
{
    return min(p.a * r.b, r.a * p.b);
}
long long calc(Tape p)
{
    int k = lower_bound(t + 1, t + n + 1, p, cmp) - t - 1;
    return x[k] * p.b + (y[n] - y[k]) * p.a;
}
int main()
{
    cin >> n;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        for (char c : s[i])
        {
            if (c == 'A')
                ++t[i].a;
            else
            {
                ++t[i].b;
                sum += t[i].a;
            }
        }
    }
    sort(t + 1, t + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
    {
        sum += x[i - 1] * t[i].b;
        x[i] = x[i - 1] + t[i].a;
        y[i] = y[i - 1] + t[i].b;
    }
    long long best = 1LL << 60;
    int cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        int len = s[i].size();
        if (len < 2)
            continue;
        int a = count(s[i].begin(), s[i].end(), 'A');
        Tape u = {a, len - a}, p = {0, 0}, r = u;
        long long base = sum - calc(u) + cost(u, u);
        for (int j = 0; j < len - 1; ++j)
        {
            if (s[i][j] == 'A')
            {
                ++p.a;
                --r.a;
            }
            else
            {
                ++p.b;
                --r.b;
            }
            long long val = base + calc(p) - cost(p, u) + calc(r) - cost(r, u);
            val += cost(p, r) - p.a * r.b;
            if (val < best)
            {
                best = val;
                cnt = 0;
            }
            if (val == best)
                ++cnt;
        }
    }
    cout << best << " " << cnt << "\n";
}
