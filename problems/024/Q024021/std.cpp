#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
long long a[N], s[N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1);
    for (int i = 1; i <= n; ++i)
        s[i] = s[i - 1] + a[i];
    while (q--)
    {
        int k;
        cin >> k;
        long long b = 1;
        if (k > 0)
            b = max(b, s[n] - s[n - k + 1] + 1);
        if (k < n)
            b = max(b, s[n] - s[k + 1] + 1);
        long long t = s[n] + k * b;
        int len = 1;
        while (t >= 2)
        {
            t /= 2;
            ++len;
        }
        cout << b << " " << len << "\n";
    }
}
