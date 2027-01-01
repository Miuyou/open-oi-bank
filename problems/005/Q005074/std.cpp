#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
map<int, int> last;
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        long long a = i - last[x], b = n - i + 1;
        ans = (ans + a * b * (a + b) / 2) % mod;
        last[x] = i;
    }
    cout << ans;
}
