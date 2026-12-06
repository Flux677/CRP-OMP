new MySQL:c_SQL;
stock DBConnect() {
	new MySQLOpt: option_id = mysql_init_options();

	mysql_set_option(option_id, AUTO_RECONNECT, true);

	c_SQL = mysql_connect(MYSQL_HOST, MYSQL_USER, MYSQL_PASS, MYSQL_DB, option_id);
	if (c_SQL == MYSQL_INVALID_HANDLE || mysql_errno(c_SQL) != 0)
	{
		print("MySQL connection failed. Server is shutting down.");
		SendRconCommand("exit");
		return 0;
	}
	print("MySQL connection is successful.");
	return 1;
}

stock DBDisconnect() {
	if(c_SQL != MYSQL_INVALID_HANDLE) mysql_close(c_SQL);
	return 1;
}
