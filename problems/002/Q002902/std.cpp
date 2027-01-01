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
const int M = 1000000007;
int lcnt[N], rcnt[N];
int main()
{
    cin >> s;
    build();
    for (int i = 0; i < n; ++i)
    {
        lcnt[i - d[i] + 1]++;
        lcnt[i + 1]--;
        rcnt[i]++;
        rcnt[i + d[i]]--;
        lcnt[i - e[i]]++;
        lcnt[i]--;
        rcnt[i]++;
        rcnt[i + e[i]]--;
    }
    long long ans = 0, sum = 0;
    for (int i = 0; i < n; ++i)
    {
        if (i)
        {
            lcnt[i] += lcnt[i - 1];
            rcnt[i] += rcnt[i - 1];
        }
        ans = (ans + sum * lcnt[i]) % M;
        sum = (sum + rcnt[i]) % M;
    }
    cout << ans;
}
