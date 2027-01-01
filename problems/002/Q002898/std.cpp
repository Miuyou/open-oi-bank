#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int d[N], e[N], n;
string s;
void build()
{
    n = s.size();
    for (int i = 0, l = 0, r = -1; i < n; ++i)
    {
        int k = i > r ? 1 : min(d[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < n && s[i - k] == s[i + k])
            k++;
        d[i] = k;
        if (i + k - 1 > r)
        {
            l = i - k + 1;
            r = i + k - 1;
        }
    }
    for (int i = 0, l = 0, r = -1; i < n; ++i)
    {
        int k = i > r ? 0 : min(e[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 && i + k < n && s[i - k - 1] == s[i + k])
            k++;
        e[i] = k;
        if (i + k - 1 > r)
        {
            l = i - k;
            r = i + k - 1;
        }
    }
}
int main()
{
    int l, r;
    cin >> s >> l >> r;
    build();
    long long ans = 0;
    for (int i = 0; i < n; ++i)
    {
        ans += max(0, min(d[i], (r + 1) / 2) - (l + 2) / 2 + 1);
        ans += max(0, min(e[i], r / 2) - (l + 1) / 2 + 1);
    }
    cout << ans;
}
