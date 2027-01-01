#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    if (n <= a)
        cout << 5 * n;
    else if (n <= b)
        cout << 5 * a + 3 * (n - a);
    else
        cout << 5 * a + 3 * (b - a) + 2 * (n - b);
}
