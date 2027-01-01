#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s, ans;
    int d, cnt = 0;
    cin >> s >> d;
    sort(s.begin(), s.end());
    do
    {
        if (s[0] == '0')
            continue;
        long long x = 0;
        for (char c : s)
            x = (x * 10 + c - '0') % d;
        if (!x)
        {
            if (!cnt)
                ans = s;
            cnt++;
        }
    } while (next_permutation(s.begin(), s.end()));
    cout << cnt << " " << (cnt ? ans : "-1");
}
