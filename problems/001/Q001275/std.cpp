#include <bits/stdc++.h>
using namespace std;
int cnt[10];
int main()
{
    string s;
    int k, sum = 0;
    cin >> s >> k;
    for (char c : s)
        sum += c - '0';
    int n = s.size(), d = abs(sum - k);
    for (int i = 0; i < n; ++i)
    {
        int x = s[i] - '0';
        if (sum < k)
            ++cnt[9 - x];
        else
            ++cnt[x - (i == 0 && n > 1)];
    }
    int ans = 0;
    for (int i = 9; i && d > 0; --i)
    {
        int t = min(cnt[i], (d + i - 1) / i);
        d -= t * i;
        ans += t;
    }
    cout << (d > 0 ? -1 : ans);
}
