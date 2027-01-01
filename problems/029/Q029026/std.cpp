#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int z;
        cin >> z;
        if (i == 1 || z != n - i + 1)
            continue;
        int p = i - 1;
        cout << p << " " << (n % p ? 0 : n / p) << "\n";
    }
    cout << n << " 1\n";
}
