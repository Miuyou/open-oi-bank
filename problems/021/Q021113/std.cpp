#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long d[N];
int main()
{
    int n, k;
    cin >> n >> k;
    long long ans = 0, x = 0, y = 0;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        int a = 0, b = 0;
        for (char c : s)
        {
            if (c == 'A')
                ++a;
            else
            {
                ++b;
                ans += x + a;
            }
        }
        d[i] = a * y - x * b;
        x += a;
        y += b;
    }
    sort(d + 2, d + n + 1);
    for (int i = 2; i <= k + 1; ++i)
        ans += d[i];
    cout << ans << "\n";
}
