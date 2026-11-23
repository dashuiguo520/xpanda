// Copyright (c) rAthena Dev Teams - Licensed under GNU GPL
// For more information, see LICENCE in the main folder

/**
 * Custom Script Commands
 * Place the body of custom script commands in this file.
 * Format:
 *	BUILDIN_FUNC(command_name)
 *	{
 *		<code>;
 *	}
 **/

/// getnpctype({<npc_id>})
/// Returns the subtype of an NPC (enum npc_subtype), or -1 if the given id is not an NPC.
/// If no id is given, the NPC that invoked the script is used.
BUILDIN_FUNC(getnpctype)
{
	TBL_NPC *nd = nullptr;

	if (script_hasdata(st, 2))
		nd = map_id2nd(script_getnum(st, 2));
	else
		nd = map_id2nd(st->oid);

	script_pushint(st, nd != nullptr ? static_cast<int32>(nd->subtype) : -1);
	return SCRIPT_CMD_SUCCESS;
}

/// getnpctypestr({<npc_id>})
/// Returns the subtype of an NPC as readable text ("warp", "shop", ...), or "" if not an NPC.
BUILDIN_FUNC(getnpctypestr)
{
	TBL_NPC *nd = nullptr;
	const char *type = "";

	if (script_hasdata(st, 2))
		nd = map_id2nd(script_getnum(st, 2));
	else
		nd = map_id2nd(st->oid);

	if (nd != nullptr) {
		switch (nd->subtype) {
			case NPCTYPE_WARP:       type = "warp";       break;
			case NPCTYPE_SHOP:       type = "shop";       break;
			case NPCTYPE_SCRIPT:     type = "script";     break;
			case NPCTYPE_CASHSHOP:   type = "cashshop";   break;
			case NPCTYPE_ITEMSHOP:   type = "itemshop";   break;
			case NPCTYPE_POINTSHOP:  type = "pointshop";  break;
			case NPCTYPE_TOMB:       type = "tomb";       break;
			case NPCTYPE_MARKETSHOP: type = "marketshop"; break;
			case NPCTYPE_BARTER:     type = "barter";     break;
			default:                 type = "unknown";    break;
		}
	}

	script_pushconststr(st, type);
	return SCRIPT_CMD_SUCCESS;
}
