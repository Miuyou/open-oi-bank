#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, a;
    cin >> n >> a;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= i; ++j)
        {
            int k = i % 2 == 1 ? a + j - 1 : a + i - j;
            if (j > 1)
                cout << ' ';
            cout << i * k;
        }
        cout << '\n';
    }
}
