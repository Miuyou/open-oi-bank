#include <bits/stdc++.h>
using namespace std;
int m[2010], a[2010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> m[i] >> a[i];
        for (int j = 1; j < i; ++j)
            if ((a[i] - a[j]) % gcd(m[i], m[j]))
            {
                cout << i;
                return 0;
            }
    }
    cout << 0;
}
