#pragma once
#include "clsLogin.h"

int main()
{
    while (true) //this is the differenc to make the project will not exist
    {
        if (!clsLogin::ShowLoginScreen())
            break;
    }

    return 0;


}