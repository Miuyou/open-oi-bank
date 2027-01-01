#include <bits/stdc++.h>
using namespace std;
const int N = 5000 + 10;
char s[N], p[N];

int main()
{
    cin >> (s + 1) >> (p + 1);
    int n = strlen(s + 1), m = strlen(p + 1), ans = 0;
    for (int i = 1; i + m - 1 <= n; ++i)
    {
        int l = 1, r = m;
        while (l <= m && s[i + l - 1] == p[l])
            ++l;
        if (l > m)
            continue;
        while (s[i + r - 1] == p[r])
            --r;
        int j = l;
        while (j <= r && s[i + l + r - j - 1] == p[j])
            ++j;
        if (j <= r)
            continue;
        ++ans;
        while (l > 1 && r < m && s[i + l - 2] == s[i + r])
        {
            --l;
            ++r;
            ++ans;
        }
    }
    cout << ans;
}
