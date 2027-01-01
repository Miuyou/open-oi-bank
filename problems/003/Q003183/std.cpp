#include <bits/stdc++.h>
using namespace std;
long long a[200005];
int main()
{
    int n;
    long long t, sum = 0;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &a[i]);
        sum += a[i];
    }
    long long d = gcd(sum * sum, t);
    cout << sum * sum / d << " " << t / d << "\n";
    for (int i = 1; i <= n; ++i)
    {
        if (t * a[i] % sum)
        {
            cout << "NO";
            return 0;
        }
    }
    cout << "YES";
}
