#include <bits/stdc++.h>
using namespace std;
int a[200010], top;
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        int x;
        cin >> x;
        while (top && a[top] == x)
        {
            --top;
            ++x;
        }
        a[++top] = x;
        cout << top << " " << x << "\n";
    }
}
