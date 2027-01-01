#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct seg
{
    int l, r;
    bool operator<(const seg &b) const
    {
        return l + r < b.l + b.r;
    }
} a[N];
vector<int> v;
struct tree
{
    int c[N * 2];
    long long s[N * 2];
    long long calc(int x)
    {
        int p = v.end() - lower_bound(v.begin(), v.end(), x);
        long long ans = 0;
        for (int i = p; i; i -= i & -i)
            ans += s[i] - 1LL * (x - 1) * c[i];
        for (int i = p; i <= (int)v.size(); i += i & -i)
        {
            ++c[i];
            s[i] += x;
        }
        return ans;
    }
} lefts, rights;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].l >> a[i].r;
        v.push_back(a[i].l);
        v.push_back(a[i].r);
    }
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    sort(a + 1, a + n + 1);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans += lefts.calc(a[i].l);
        ans += rights.calc(a[i].r);
    }
    cout << ans;
}
