#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, f = 0;
    string a, b;
    cin >> n >> a >> b;
    long long ans = 0;
    for (int i = n; i; --i)
    {
        if (a[i - 1] < b[i - 1])
            f = n - i + 1;
        if (a[i - 1] > b[i - 1])
            f = 0;
        ans += 1LL * i * f;
    }
    cout << ans;
}
