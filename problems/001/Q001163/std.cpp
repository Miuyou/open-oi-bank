#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    char c;
    cin >> n >> c;
    for (int i = 1; i <= 2 * n - 1; ++i)
    {
        int d = abs(i - n);
        for (int j = 1; j <= d; ++j)
            cout << ' ';
        cout << c;
        if (d < n - 1)
        {
            for (int j = 1; j <= 2 * (n - d) - 3; ++j)
                cout << ' ';
            cout << c;
        }
        cout << '\n';
    }
}
