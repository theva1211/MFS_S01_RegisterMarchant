RegisterMerchant()
{

	web_set_sockets_option("SSL_VERSION", "AUTO");
	web_set_sockets_option("INITIAL_AUTH", "BASIC");
	web_set_max_html_param_len("999");

	
	web_set_user("USER_CLIENT_APP", 
		lr_unmask("69aa9009800dcd37b8e79607"), 
		"124.123.109.112:8701");

	lr_start_transaction("MFS_S01_RegisterMerchant_T01_Launch");
	
	web_url("124.123.109.112:8701", 
		"URL={p_URL}", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=text/html", 
		"Referer=", 
		"Snapshot=t1.inf", 
		"Mode=HTML", 
		LAST);
	
	lr_end_transaction("MFS_S01_RegisterMerchant_T01_Launch",LR_AUTO);

	lr_think_time(thinktime);
	
	web_reg_save_param_ex("ParamName=c_authToken", "LB=access_token\":\"", "RB=\",\"token_type","Ordinal=1", LAST);
	
	lr_start_transaction("MFS_S01_RegisterMerchant_T02_Login");

	web_custom_request("token", 
		"URL={p_URL}oauth/token?grant_type=password&username={p_username}&password={p_pwd}", 
		"Method=POST", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=application/json", 
		"Referer=login?returnUrl=%2Fvalidate", 
		"Snapshot=t2.inf", 
		"Mode=HTML", 
		"EncType=", 
		LAST);

	web_add_auto_header("Authorization", "Bearer {c_authToken}");
	
	web_reg_save_param_ex("ParamName=c_question", "LB=question\":\"", "RB=\",\"", LAST);
	web_reg_save_param_ex("ParamName=c_questionID", "LB=id\":", "RB=,\"question", LAST);
	
	web_url("secQue", 
		"URL={p_URL}adminPortal/secQue", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=application/json", 
		"Referer=validate", 
		"Snapshot=t3.inf", 
		"Mode=HTML", 
		LAST);

	lr_end_transaction("MFS_S01_RegisterMerchant_T02_Login",LR_AUTO);

	lr_think_time(thinktime);
	
	if(strcmp(lr_eval_string("{c_question}"), "What is Your Mother name")==0){
    	stranswer="mother";
	}else if(strcmp(lr_eval_string("{c_question}"), "Which is Your Country")==0){
    	stranswer="india";
	}else{
    	stranswer="father";
	}
	
	lr_save_string(stranswer, "stranswer");
	
	lr_start_transaction("MFS_S01_RegisterMerchant_T03_SecurityQuestion");

	web_custom_request("secVal", 
		"URL={p_URL}adminPortal/secVal", 
		"Method=POST", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=application/json", 
		"Referer=validate", 
		"Snapshot=t4.inf", 
		"Mode=HTML", 
		"EncType=application/json", 
		"Body={\"id\":{c_questionID},\"question\":\"{c_question}\",\"answer\":\"{stranswer}\"}", 
		LAST);

	lr_end_transaction("MFS_S01_RegisterMerchant_T03_SecurityQuestion",LR_AUTO);

	lr_think_time(thinktime);

	lr_start_transaction("MFS_S01_RegisterMerchant_T04_Navigate_Merchants_Tab");

	web_url("4", 
		"URL={p_URL}adminPortal/getHolderType/4", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=application/json", 
		"Referer={p_URL}merchants", 
		"Snapshot=t5.inf", 
		"Mode=HTML", 
		LAST);

	web_url("getAllStatus", 
		"URL={p_URL}adminPortal/getAllStatus", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=application/json", 
		"Referer={p_URL}merchants", 
		"Snapshot=t6.inf", 
		"Mode=HTML", 
		LAST);

	web_url("getAllType", 
		"URL={p_URL}adminPortal/getAllType", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=application/json", 
		"Referer={p_URL}merchants", 
		"Snapshot=t7.inf", 
		"Mode=HTML", 
		LAST);

	web_url("getAllLanguages", 
		"URL={p_URL}adminPortal/getAllLanguages", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=application/json", 
		"Referer={p_URL}merchants", 
		"Snapshot=t8.inf", 
		"Mode=HTML", 
		LAST);

	web_url("getAllPortalVersion", 
		"URL={p_URL}adminPortal/getAllPortalVersion", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=application/json", 
		"Referer={p_URL}merchants", 
		"Snapshot=t9.inf", 
		"Mode=HTML", 
		LAST);

	lr_end_transaction("MFS_S01_RegisterMerchant_T04_Navigate_Merchants_Tab",LR_AUTO);

	lr_think_time(thinktime);
	
	web_reg_save_param_ex("ParamName=c_referenceNumber", "LB=data\":\"", "RB=\"}", LAST);
	
	lr_start_transaction("MFS_S01_RegisterMerchant_T05_Save_Merchant");

	web_url("genReference", 
		"URL={p_URL}adminPortal/genReference", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=application/json", 
		"Referer={p_URL}merchants", 
		"Snapshot=t10.inf", 
		"Mode=HTML", 
		LAST);

	lr_end_transaction("MFS_S01_RegisterMerchant_T05_Save_Merchant",LR_AUTO);

	lr_think_time(thinktime);
	
	lr_param_sprintf("MerchantName", "%s%s%s%s%s", lr_eval_string("{p_randomLetter}"), lr_eval_string("{p_randomLetter}"), lr_eval_string("{p_randomLetter}"), lr_eval_string("{p_randomLetter}"), lr_eval_string("{p_randomLetter}"));
	
	web_reg_save_param_ex("ParamName=c_token", "LB=genToken\":\"", "RB=\"}", LAST);
	
	lr_start_transaction("MFS_S01_RegisterMerchant_T06_Click_Process");

	web_custom_request("registerMerchant", 
		"URL={p_URL}adminPortal/registerMerchant", 
		"Method=POST", 
		"TargetFrame=", 
		"Resource=0", 
		"RecContentType=application/json", 
		"Referer={p_URL}merchants", 
		"Snapshot=t11.inf", 
		"Mode=HTML", 
		"EncType=application/json", 
		"Body={\"msisdn\":\"{c_referenceNumber}\",\"name\":\"{MerchantName}\",\"emailAddress\":\"{MerchantName}@{MerchantName}.com\",\"language\":\"ENGLISH\",\"protocolVersion\":\"\",\"serviceUri\":\"\",\"walletStatus\":\"1\",\"dfsWalletBank\":[{\"bankwalletid\":\"7\",\"bankAccount\":\"{p_bankAccountNumber}\",\"bankAccountHashCode\":null,\"walletBankId\":null}],\"dfsRegisterAgent\":{\"companyName\":\"{MerchantName}\",\"alternativeEmailAddress1\":\"\",\"alternativeEmailAddress2\":\"\",\"smsAddress\":\"\",\"kvkId\":\"\",\"contactNo\":\"{p_contactNumber}\",\""
		"locality\":\"{p_locality}\",\"companyAddress\":\"\",\"type_id\":\"1\",\"registerAgentId\":\"\"},\"dfsProfilePictureDto\":{\"profilePicture\":\"\"},\"walletId\":\"\",\"file\":\"\",\"date\":\"{p_date}T07:42:25.892Z\"}", 
		LAST);

	web_submit_data("{c_referenceNumber}", 
		"Action={p_URL}adminPortal/merchantVal/{c_referenceNumber}", 
		"Method=POST", 
		"EncType=multipart/form-data", 
		"TargetFrame=", 
		"RecContentType=application/json", 
		"Referer={p_URL}merchants", 
		"Snapshot=t12.inf", 
		"Mode=HTML", 
		ITEMDATA, 
		"Name=token", "Value={c_token}", ENDITEM, 
		"Name=file", "Value=", ENDITEM, 
		LAST);

	lr_end_transaction("MFS_S01_RegisterMerchant_T06_Click_Process",LR_AUTO);

	lr_think_time(thinktime);
	
	lr_start_transaction("MFS_S01_RegisterMerchant_T07_Logout");

	//There is no request sent to the server
	
	lr_end_transaction("MFS_S01_RegisterMerchant_T07_Logout",LR_AUTO);

	return 0;
}