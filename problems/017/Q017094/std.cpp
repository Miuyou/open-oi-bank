#include <bits/stdc++.h>
using namespace std;
char s[1000010];
int cnt[26];
int main()
{
    int n, l, r;
    cin >> n >> l >> r >> (s + 1);
    long long ans = r - l + 1;
    for (int j = l + 1; j <= n; ++j)
    {
        ++cnt[s[j - l] - 'a'];
        if (j > r + 1)
            --cnt[s[j - r - 1] - 'a'];
        ans += min(j - 1, r) - l + 1 - cnt[s[j] - 'a'];
    }
    cout << ans;
}
