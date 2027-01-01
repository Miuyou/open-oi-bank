#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    if (m > 0 && n > 0 && n % m == 0)
        cout << n / m;
    else
        cout << "NO";
}
