#include <bits/stdc++.h>
using namespace std;
const int N = 1200 + 10;
long long a[N];
map<long long, int> cnt;
int main()
{
    int n, d;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = 0;
    for (int k = d + 2; k < n; ++k)
    {
        int j = k - d;
        for (int i = 1; i < j; ++i)
            cnt[a[i] + a[j]]++;
        for (int l = k + 1; l <= n; ++l)
        {
            auto it = cnt.find(a[k] + a[l]);
            if (it != cnt.end())
                ans += it->second;
        }
    }
    cout << ans;
}
