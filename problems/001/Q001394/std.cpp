#include <bits/stdc++.h>
using namespace std;
long long count_pair(long long x)
{
    return x * (x - 1) / 2;
}
int main()
{
    long long n, t, m;
    cin >> n >> t >> m;
    if (m == 1)
    {
        cout << "0 0";
        return 0;
    }
    long long a = n / t, b = n % t, x = (n - t) / (m - 1), y = (n - t) % (m - 1);
    cout << (t - b) * count_pair(a) + b * count_pair(a + 1) << " ";
    cout << x * count_pair(m) + count_pair(y + 1);
}
