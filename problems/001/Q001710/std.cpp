#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int a[N];
int main()
{
    string s;
    cin >> s;
    int top = 0, ans = 0;
    for (char c : s)
    {
        if (c >= '0' && c <= '9')
        {
            a[++top] = c - '0';
            ans = max(ans, top);
            continue;
        }
        if (top < (c == '?' ? 3 : 2))
        {
            cout << "ERROR";
            return 0;
        }
        int y = a[top--], x = a[top--];
        if (c == '?')
            a[top] = a[top] ? x : y;
        else
            a[++top] = c == '+' ? x + y : x - y;
    }
    if (top == 1)
        cout << a[1] << " " << ans;
    else
        cout << "ERROR";
}
