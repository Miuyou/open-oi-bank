#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
using key = pair<long long, long long>;
key a[N];
map<key, int> cnt;
char s[N];
int main()
{
    int n, l, r;
    long long p, q, w;
    cin >> n >> l >> r >> p >> q >> w >> (s + 1);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        a[i] = a[i - 1];
        if (s[i] == 'A')
        {
            a[i].first += q;
            a[i].second += w;
        }
        if (s[i] == 'B')
            a[i].first -= p;
        if (s[i] == 'C')
            a[i].second -= p;
        if (i >= l)
            ++cnt[a[i - l]];
        if (i > r)
            --cnt[a[i - r - 1]];
        ans += cnt[a[i]];
    }
    cout << ans;
}
