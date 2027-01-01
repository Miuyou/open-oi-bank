#include <bits/stdc++.h>
using namespace std;
int signat(int i)
{
    return i % 2 ? -1 : 1;
}
int main()
{
    int n;
    string s;
    cin >> n >> s;
    int d = 0, cnt[2][10] = {};
    for (int i = 0; i < n; ++i)
        d += signat(i) * (s[i] - '0');
    long long ans = 0;
    int tail = 10 * (s[n - 2] - '0') + s[n - 1] - '0';
    if (tail % 4 == 0)
    {
        for (int j = 0; j < n - 2; ++j)
        {
            int b = s[j] - '0';
            for (int h = 0; h < 2; ++h)
            {
                for (int a = 0; a <= 9; ++a)
                {
                    int x = d + (signat(h) - signat(j)) * (b - a);
                    if (x % 11 == 0)
                        ans += cnt[h][a];
                }
            }
            ++cnt[j % 2][b];
        }
    }
    for (int j = n - 2; j < n; ++j)
    {
        for (int i = 0; i < j; ++i)
        {
            int x = d + (signat(i) - signat(j)) * (s[j] - s[i]);
            if (x % 11)
                continue;
            swap(s[i], s[j]);
            int v = 10 * (s[n - 2] - '0') + s[n - 1] - '0';
            if (v % 4 == 0)
                ++ans;
            swap(s[i], s[j]);
        }
    }
    cout << ans;
}
