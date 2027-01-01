#include <bits/stdc++.h>
using namespace std;
int cnt[10];
int main()
{
    string s, ans;
    cin >> s;
    for (char c : s)
        cnt[c - '0']++;
    for (int i = 0; i <= 8; i += 2)
    {
        if (!cnt[i])
            continue;
        cnt[i]--;
        int k = 1;
        while (k <= 9 && !cnt[k])
            k++;
        if (k <= 9 || s.size() == 1)
        {
            string t;
            if (k <= 9)
            {
                t += '0' + k;
                cnt[k]--;
            }
            for (int j = 0; j <= 9; ++j)
                t += string(cnt[j], '0' + j);
            t += '0' + i;
            if (ans.empty() || t < ans)
                ans = t;
            if (k <= 9)
                cnt[k]++;
        }
        cnt[i]++;
    }
    if (ans.empty())
        cout << -1;
    else
        cout << ans;
}
