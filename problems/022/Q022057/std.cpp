#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int fail[N], go[N][2], cnt[N];
long long sum[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 0; i <= n; ++i)
        cin >> fail[i] >> go[i][0] >> go[i][1];
    string t;
    cin >> t;
    int u = 0;
    for (int i = 0; i < int(t.size()); ++i)
    {
        u = go[u][t[i] - 'a'];
        ++cnt[u];
        sum[u] += i + 1;
    }
    for (int i = n; i >= 1; --i)
    {
        cnt[fail[i]] += cnt[i];
        sum[fail[i]] += sum[i];
    }
    for (int i = 1; i <= n; ++i)
        cout << cnt[i] << " " << sum[i] << "\n";
}
