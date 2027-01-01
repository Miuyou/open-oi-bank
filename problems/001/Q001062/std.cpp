#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        int id;
        string s;
        cin >> id;
        cin.get();
        getline(cin, s);
        cout << '[' << id << "] " << s << '\n';
    }
}
