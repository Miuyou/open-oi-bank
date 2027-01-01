#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    if (n % k)
    {
        cout << "0\n";
        return 0;
    }
    long long f = 1 % m;
    for (int i = k; i <= n; i += k)
    {
        for (int j = 1; j < k; ++j)
            f = f * (i - j) % m;
        f = f * (i - k + 1) % m;
    }
    cout << f << "\n";
}
