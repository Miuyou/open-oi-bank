#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
long long a[N];
map<long long, int> cnt;
bool check(long long p)
{
    auto f = cnt;
    for (int i = 1; i <= n; ++i)
    {
        long long d = abs(p - a[i]);
        if (!f[d])
            return false;
        --f[d];
    }
    return true;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long d = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        ++cnt[x];
        d = max(d, x);
    }
    long long l = *min_element(a + 1, a + n + 1);
    long long r = *max_element(a + 1, a + n + 1);
    set<long long> cand = {l + d, r - d};
    vector<long long> ans;
    for (long long p : cand)
        if (check(p))
            ans.push_back(p);
    cout << ans.size();
    for (long long p : ans)
        cout << " " << p;
}
