#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int d[N];
long long s[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> d[i];
    sort(d + 1, d + n + 1, greater<int>());
    for (int i = 1; i <= n; ++i)
        s[i] = s[i - 1] + d[i];
    if (s[n] % 2)
    {
        cout << "-1 0\n";
        return 0;
    }
    int r = n;
    for (int k = 1; k <= n; ++k)
    {
        while (r && d[r] < k)
            --r;
        int j = max(k, r);
        long long cap = 1LL * k * (j - 1) + s[n] - s[j];
        if (s[k] > cap)
        {
            cout << k << " " << s[k] - cap << "\n";
            return 0;
        }
    }
    cout << "0 0\n";
}
