

int cmd_number(char * cmd){
	char **cmds = {{"PRINT"}, {"STACK"}};

	for(int i = 0; i < 2; i++){
		if (!strcmp(cmds[i], cmd))
			return i;
	}

	return -1;
}
void handle_cmd(char * cmd){
	int cmd_num = cmd_number(cmd);
	if (cmd_num == -1)
		put_string("\ncommand not found\n");
	
	switch (cmd_num) {
		case PRINT:
			
			break;

		case STACK:
			break;
	}
}
