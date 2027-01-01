#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    int k;
    cin >> n >> k;
    for (int x = 1; x <= 2; ++x)
    {
        if (n < k * x || (n - k * x) % 2)
            continue;
        for (int i = 1; i < k; ++i)
            cout << x << " ";
        cout << n - (k - 1) * x;
        return 0;
    }
    cout << -1;
}
