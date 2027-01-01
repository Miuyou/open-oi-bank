#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int f[N];
int main()
{
    string s;
    cin >> s;
    int top = 0;
    for (char c : s)
    {
        if (c >= 'a' && c <= 'z')
            f[++top] = 1;
        else
        {
            int b = f[top--], a = f[top--];
            int ans = max(a, b + 1);
            if (c != '-')
                ans = min(ans, max(b, a + 1));
            f[++top] = ans;
        }
    }
    cout << f[1];
}
