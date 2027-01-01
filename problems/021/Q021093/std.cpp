#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int a[N], p[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ++p[a[i] + 1];
    }
    for (int i = 1; i <= n; ++i)
        p[i] += p[i - 1];
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int j = ++p[a[i]];
        ans = max(ans, abs(i - j));
    }
    cout << ans << "\n";
}
