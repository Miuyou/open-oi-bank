#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], h[N], d[N];
int main()
{
    string s;
    cin >> s;
    int n = s.size();
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> h[i];
    for (int i = 1; i <= n; ++i)
    {
        int l = max(h[i], h[i + 1]) + 1, r = n - p[i] + 1;
        if (l <= r)
        {
            ++d[l];
            --d[r + 1];
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        d[i] += d[i - 1];
        cout << d[i] << " ";
    }
}
