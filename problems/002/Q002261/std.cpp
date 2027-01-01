#include <bits/stdc++.h>
using namespace std;
int main()
{
    string s;
    cin >> s;
    int n = s.size(), i = n - 2;
    while (i >= 0 && s[i] <= s[i + 1])
        i--;
    if (i < 0)
    {
        cout << "NONE";
        return 0;
    }
    int j = n - 1;
    while (s[j] >= s[i])
        j--;
    if (!i && s[j] == '0')
    {
        cout << "NONE";
        return 0;
    }
    swap(s[i], s[j]);
    reverse(s.begin() + i + 1, s.end());
    cout << s;
}
