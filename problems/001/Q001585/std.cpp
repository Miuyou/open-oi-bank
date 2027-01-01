#include <bits/stdc++.h>
using namespace std;
long long s[300010];
map<long long, int> cnt;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        s[i] = s[i - 1] + x;
    }
    long long ans = 0;
    for (int j = 1; j < n; ++j)
    {
        cnt[s[j]]++;
        auto it = cnt.find(s[n] - s[j]);
        if (it != cnt.end())
            ans += it->second;
    }
    cout << ans;
}
