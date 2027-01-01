#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int z[N];
void build(const string &s)
{
    int n = s.size();
    z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; ++i)
    {
        if (i <= r)
            z[i] = min(r - i + 1, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]])
            z[i]++;
        if (i + z[i] - 1 > r)
        {
            l = i;
            r = i + z[i] - 1;
        }
    }
}
int n, k;
bool check(int m)
{
    int cnt = 0;
    for (int i = 0; i + m <= n;)
    {
        if (z[i] >= m)
        {
            cnt++;
            i += m;
        }
        else
            i++;
    }
    return cnt >= k;
}
int main()
{
    string s;
    cin >> s >> k;
    n = s.size();
    build(s);
    int l = 0, r = n / k;
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
