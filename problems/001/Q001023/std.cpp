#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, c;
    cin >> a >> b >> c;
    if (c <= b)
        cout << -1;
    else
        cout << a / (c - b) + 1;
}
