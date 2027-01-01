#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long ans;
    cin >> n >> ans;
    for (int i = 1; i <= n; ++i)
    {
        long long a, b;
        cin >> a >> b;
        ans += a * b;
    }
    cout << ans;
}
