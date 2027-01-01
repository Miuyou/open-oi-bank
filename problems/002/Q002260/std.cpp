#include <bits/stdc++.h>
using namespace std;
long long a[20];
int main()
{
    int n, lim, ans = 0;
    cin >> n >> lim;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    string s;
    cin >> s;
    sort(s.begin(), s.end());
    long long best = -1000000001;
    do
    {
        long long x = a[0];
        for (int i = 1; i < n && abs(x) <= lim; ++i)
        {
            if (s[i - 1] == '+')
                x += a[i];
            if (s[i - 1] == '-')
                x -= a[i];
            if (s[i - 1] == '*')
                x *= a[i];
        }
        if (abs(x) <= lim)
        {
            ++ans;
            best = max(best, x);
        }
    } while (next_permutation(s.begin(), s.end()));
    cout << ans << " " << (ans ? best : 0) << "\n";
}
