#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, t;
    string a, b;
    cin >> n >> t >> a;
    b = a;
    while (t--)
    {
        for (int i = n - 1; i >= 1; --i)
            if (a[i - 1] == '1')
                a[i] = a[i] == '1' ? '0' : '1';
        for (int i = 1; i < n; ++i)
            if (b[i - 1] == '1')
                b[i] = b[i] == '1' ? '0' : '1';
    }
    cout << a << "\n"
         << b;
}
