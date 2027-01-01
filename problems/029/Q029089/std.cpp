#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N];
int main()
{
    int n;
    cin >> n;
    int m = 0, longest = 0, cnt = 0, peak = 0;
    long long sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (x)
        {
            a[++m] = x;
            sum += x;
            continue;
        }
        for (int j = 1; j <= m; ++j)
            if (1LL * a[j] * m > sum)
                ++cnt;
        longest = max(longest, m);
        peak = max(peak, m + cnt);
        m = 0;
        sum = 0;
    }
    cout << n << " 0\n";
    cout << longest << " " << longest << "\n";
    cout << peak << " " << longest << "\n";
}
