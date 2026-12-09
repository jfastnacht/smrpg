/**
 * Minimal interface for the Simple Chat Processor (Redux) plugin.
 *
 * The original repository (bitbucket.org/minimoney1/simple-chat-processor)
 * is no longer available, so this file only declares the part of its API
 * that SM:RPG uses (smrpg_chattags.sp). It is compatible with the
 * forwards and natives provided by the scp.smx plugin.
 */
#if defined _scp_included
	#endinput
#endif
#define _scp_included

#define MAXLENGTH_INPUT		128	// Includes \0 and is the size of the chat input box.
#define MAXLENGTH_NAME		64
#define MAXLENGTH_MESSAGE	256

#define CHATFLAGS_INVALID	0
#define CHATFLAGS_ALL		(1<<0)
#define CHATFLAGS_TEAM		(1<<1)
#define CHATFLAGS_SPEC		(1<<2)
#define CHATFLAGS_DEAD		(1<<3)

/**
 * Called before a chat message is sent. name and message can be modified.
 *
 * @param author		Author of the message. Can be changed.
 * @param recipients	Handle to an ArrayList of recipient userids.
 * @param name			Name of the author.
 * @param message		The message.
 * @return				Plugin_Continue to allow, Plugin_Changed if modified,
 *						Plugin_Handled to block the message from being sent.
 */
forward Action OnChatMessage(int &author, Handle recipients, char[] name, char[] message);

/**
 * Called after a chat message was sent.
 */
forward void OnChatMessage_Post(int author, Handle recipients, const char[] name, const char[] message);

/**
 * Returns the CHATFLAGS_* of the message currently being processed.
 */
native int GetMessageFlags();

public SharedPlugin __pl_scp =
{
	name = "scp",
	file = "scp.smx",
#if defined REQUIRE_PLUGIN
	required = 1
#else
	required = 0
#endif
};

#if !defined REQUIRE_PLUGIN
public void __pl_scp_SetNTVOptional()
{
	MarkNativeAsOptional("GetMessageFlags");
}
#endif
