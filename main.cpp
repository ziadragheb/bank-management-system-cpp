// Bank Management System - console application entry point.
#include <iostream>
#include "clsUtil.h"
#include "clsMainScreen.h"
#include "clsLoginScreen.h"
#include "clsScreen.h"
#include "clsUser.h"
#include <iomanip>
#include "Global.h"


clsUser CurrentUser = clsUser::Find("", "");

int main()
{


	
	while (true)
	{

		if (!clsLoginScreen::ShowLoginScreen())
		{
			break;
		}


	
	}


	system("pause>0");
	return 0;



}
