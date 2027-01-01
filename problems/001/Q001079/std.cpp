#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b;
    cin >> a >> b;
    long long d = abs(a - b);
    if (d <= 1 || (b != 0 && 1000000 * d <= abs(b)))
        cout << "YES";
    else
        cout << "NO";
}
