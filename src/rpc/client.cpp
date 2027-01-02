// Copyright (c) 2010 Satoshi Nakamoto
// Copyright (c) 2009-2017 The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <rpc/client.h>
#include <rpc/protocol.h>
#include <util.h>

#include <set>
#include <stdint.h>

class CRPCConvertParam
{
public:
    std::string methodName; //!< method whose params want conversion
    int paramIdx;           //!< 0-based idx of param to convert
    std::string paramName;  //!< parameter name
};

/**
 * Specify a (method, idx, name) here if the argument is a non-string RPC
 * argument and needs to be converted from JSON.
 *
 * @note Parameter indexes start from 0.
 */
static const CRPCConvertParam vRPCConvertParams[] =
{
    { "setmocktime", 0, "timestamp" },
    { "generate", 0, "nblocks" },
    { "generate", 1, "maxtries" },
    { "generatetoaddress", 0, "nblocks" },
    { "generatetoaddress", 2, "maxtries" },
    { "getnetworkhashps", 0, "nblocks" },
    { "getnetworkhashps", 1, "height" },
    { "sendtoaddress", 1, "amount" },
    { "sendtoaddress", 4, "subtractfeefromamount" },
    { "sendtoaddress", 5 , "replaceable" },
    { "sendtoaddress", 6 , "conf_target" },
    { "settxfee", 0, "amount" },
    { "getreceivedbyaddress", 1, "minconf" },
    { "getreceivedbyaccount", 1, "minconf" },
    { "listreceivedbyaddress", 0, "minconf" },
    { "listreceivedbyaddress", 1, "include_empty" },
    { "listreceivedbyaddress", 2, "include_watchonly" },
    { "listreceivedbyaccount", 0, "minconf" },
    { "listreceivedbyaccount", 1, "include_empty" },
    { "listreceivedbyaccount", 2, "include_watchonly" },
    { "getbalance", 1, "minconf" },
    { "getbalance", 2, "include_watchonly" },
    { "getblockhash", 0, "height" },
    { "waitforblockheight", 0, "height" },
    { "waitforblockheight", 1, "timeout" },
    { "waitforblock", 1, "timeout" },
    { "waitfornewblock", 0, "timeout" },
    { "move", 2, "amount" },
    { "move", 3, "minconf" },
    { "sendfrom", 2, "amount" },
    { "sendfrom", 3, "minconf" },
    { "listtransactions", 1, "count" },
    { "listtransactions", 2, "skip" },
    { "listtransactions", 3, "include_watchonly" },
    { "listaccounts", 0, "minconf" },
    { "listaccounts", 1, "include_watchonly" },
    { "walletpassphrase", 1, "timeout" },
    { "getblocktemplate", 0, "template_request" },
    { "listsinceblock", 1, "target_confirmations" },
    { "listsinceblock", 2, "include_watchonly" },
    { "listsinceblock", 3, "include_removed" },
    { "sendmany", 1, "amounts" },
    { "sendmany", 2, "minconf" },
    { "sendmany", 4, "subtractfeefrom" },
    { "sendmany", 5 , "replaceable" },
    { "sendmany", 6 , "conf_target" },
    { "addmultisigaddress", 0, "nrequired" },
    { "addmultisigaddress", 1, "keys" },
    { "createmultisig", 0, "nrequired" },
    { "createmultisig", 1, "keys" },
    { "listunspent", 0, "minconf" },
    { "listunspent", 1, "maxconf" },
    { "listunspent", 2, "addresses" },
    { "listunspent", 3, "include_unsafe" },
    { "listunspent", 4, "query_options" },
    { "getblock", 1, "verbosity" },
    { "getblock", 1, "verbose" },
    { "getblockheader", 1, "verbose" },
    { "getchaintxstats", 0, "nblocks" },
    { "gettransaction", 1, "include_watchonly" },
    { "getrawtransaction", 1, "verbose" },
    { "createrawtransaction", 0, "inputs" },
    { "createrawtransaction", 1, "outputs" },
    { "createrawtransaction", 2, "locktime" },
    { "createrawtransaction", 3, "replaceable" },
    { "createrawbct", 0, "inputs" },                // Cascoin: Labyrinth: Create a Raw BCT
    { "createrawbct", 1, "mice_count" },             // Cascoin: Labyrinth: Create a Raw BCT
    { "createrawbct", 3, "community_contrib" },     // Cascoin: Labyrinth: Create a Raw BCT
    { "createrawbct", 4, "locktime" },              // Cascoin: Labyrinth: Create a Raw BCT
    { "createmice", 0, "mousecount" },                // Cascoin: Labyrinth: Create a BCT
    { "createmice", 1, "community_contrib" },       // Cascoin: Labyrinth: Create a BCT
    { "getmousecost", 0, "height" },                  // Cascoin: Labyrinth: Get cost of a single mouse
    { "getlabyrinthinfo", 0, "include_dead" },           // Cascoin: Labyrinth: Get labyrinth info
    { "getlabyrinthinfo", 1, "min_cheese_confirms" },     // Cascoin: Labyrinth: Get labyrinth info
    { "getbctinfo", 1, "min_cheese_confirms" },      // Cascoin: Labyrinth: Get single BCT info
    { "getnetworklabyrinthinfo", 0, "include_graph" },   // Cascoin: Labyrinth: Get network labyrinth info
    { "setlabyrinthparams", 0, "labyrinthcheckdelay"},        // Cascoin: Labyrinth: Mining optimisations: Set labyrinth mining params
    { "setlabyrinthparams", 1, "labyrinthcheckthreads"},      // Cascoin: Labyrinth: Mining optimisations: Set labyrinth mining params
    { "setlabyrinthparams", 2, "labyrinthearlyabort"},        // Cascoin: Labyrinth: Mining optimisations: Set labyrinth mining params
    { "decoderawtransaction", 1, "iswitness" },
    { "signrawtransaction", 1, "prevtxs" },
    { "signrawtransaction", 2, "privkeys" },
    { "sendrawtransaction", 1, "allowhighfees" },
    { "combinerawtransaction", 0, "txs" },
    { "fundrawtransaction", 1, "options" },
    { "fundrawtransaction", 2, "iswitness" },
    { "gettxout", 1, "n" },
    { "gettxout", 2, "include_mempool" },
    { "gettxoutproof", 0, "txids" },
    { "lockunspent", 0, "unlock" },
    { "lockunspent", 1, "transactions" },
    { "importprivkey", 2, "rescan" },
    { "importaddress", 2, "rescan" },
    { "importaddress", 3, "p2sh" },
    { "importpubkey", 2, "rescan" },
    { "importmulti", 0, "requests" },
    { "importmulti", 1, "options" },
    { "verifychain", 0, "checklevel" },
    { "verifychain", 1, "nblocks" },
    { "pruneblockchain", 0, "height" },
    { "keypoolrefill", 0, "newsize" },
    { "getrawmempool", 0, "verbose" },
    { "estimatefee", 0, "nblocks" },
    { "estimatesmartfee", 0, "conf_target" },
    { "estimaterawfee", 0, "conf_target" },
    { "estimaterawfee", 1, "threshold" },
    { "prioritisetransaction", 1, "dummy" },
    { "prioritisetransaction", 2, "fee_delta" },
    { "setban", 2, "bantime" },
    { "setban", 3, "absolute" },
    { "setnetworkactive", 0, "state" },
    { "getmempoolancestors", 1, "verbose" },
    { "getmempooldescendants", 1, "verbose" },
    { "bumpfee", 1, "options" },
    { "logging", 0, "include" },
    { "logging", 1, "exclude" },
    { "disconnectnode", 1, "nodeid" },
    { "addwitnessaddress", 1, "p2sh" },
    // Echo with conversion (For testing only)
    { "echojson", 0, "arg0" },
    { "echojson", 1, "arg1" },
    { "echojson", 2, "arg2" },
    { "echojson", 3, "arg3" },
    { "echojson", 4, "arg4" },
    { "echojson", 5, "arg5" },
    { "echojson", 6, "arg6" },
    { "echojson", 7, "arg7" },
    { "echojson", 8, "arg8" },
    { "echojson", 9, "arg9" },
    { "rescanblockchain", 0, "start_height"},
    { "rescanblockchain", 1, "stop_height"},
    // L2 RPC commands
    { "l2_getchaininfo", 0, "chainid" },
    { "l2_getbalance", 1, "chainid" },
    { "l2_getblockbynumber", 0, "blocknumber" },
    { "l2_getblockbynumber", 1, "chainid" },
    { "l2_deploy", 1, "blocktime" },
    { "l2_deploy", 2, "gaslimit" },
    { "l2_deploy", 3, "challengeperiod" },
    { "l2_announcesequencer", 0, "stake" },
    { "l2_announcesequencer", 1, "hatscore" },
    { "l2_getsequencers", 0, "eligibleonly" },
    // Task 12: l2_deposit and l2_withdraw removed (Requirements: 11.1, 11.4)
    // Use the new burn-and-mint model: l2_createburntx, l2_sendburntx, l2_getburnstatus
    { "l2_createcommitment", 0, "blocknumber" },
    { "l2_getcommitment", 0, "blocknumber" },
    { "l2_submitfraudproof", 0, "blocknumber" },
    { "l2_createforcedtx", 3, "nonce" },
    { "l2_getminthistory", 0, "from_block" },
    { "l2_getminthistory", 1, "to_block" },
    { "l2_getwithdrawalstatus", 1, "chainid" },
    { "l2_sendtransaction", 1, "amount" },
    { "l2_sendtransaction", 2, "gas" },
    { "l2_sendtransaction", 3, "gasprice" },
    { "l2_sendtransaction", 4, "nonce" },
    { "l2_sendtransaction", 5, "chainid" },
    { "l2_getregisteredchains", 0, "activeonly" },
    { "l2_updatechainstatus", 0, "chainid" },
    // Cascoin: Web-of-Trust / reputation numeric parameters.
    // Without these, cascoin-cli passes numeric args as JSON strings, which
    // breaks handlers that read them via get_int()/get_int64() (e.g. the
    // getweightedreputation "maxdepth" argument reported "JSON value is not an
    // integer as expected"). The weight/bond/vote handlers already tolerate a
    // string, but converting here also enables named-argument invocation.
    { "getweightedreputation", 2, "maxdepth" },
    { "listtrustrelations", 0, "max_count" },
    { "listreputations", 0, "threshold" },
    { "listreputations", 1, "count" },
    { "addtrust", 1, "weight" },
    { "addtrust", 2, "bond" },
    { "sendtrustrelation", 1, "weight" },
    { "sendtrustrelation", 2, "bond" },
    { "sendbondedvote", 1, "vote" },
    { "sendbondedvote", 2, "bond" },
    { "votereputation", 1, "vote" },
    { "sendcvmvote", 1, "vote" },
};

class CRPCConvertTable
{
private:
    std::set<std::pair<std::string, int>> members;
    std::set<std::pair<std::string, std::string>> membersByName;

public:
    CRPCConvertTable();

    bool convert(const std::string& method, int idx) {
        return (members.count(std::make_pair(method, idx)) > 0);
    }
    bool convert(const std::string& method, const std::string& name) {
        return (membersByName.count(std::make_pair(method, name)) > 0);
    }
};

CRPCConvertTable::CRPCConvertTable()
{
    const unsigned int n_elem =
        (sizeof(vRPCConvertParams) / sizeof(vRPCConvertParams[0]));

    for (unsigned int i = 0; i < n_elem; i++) {
        members.insert(std::make_pair(vRPCConvertParams[i].methodName,
                                      vRPCConvertParams[i].paramIdx));
        membersByName.insert(std::make_pair(vRPCConvertParams[i].methodName,
                                            vRPCConvertParams[i].paramName));
    }
}

static CRPCConvertTable rpcCvtTable;

/** Non-RFC4627 JSON parser, accepts internal values (such as numbers, true, false, null)
 * as well as objects and arrays.
 */
UniValue ParseNonRFCJSONValue(const std::string& strVal)
{
    UniValue jVal;
    if (!jVal.read(std::string("[")+strVal+std::string("]")) ||
        !jVal.isArray() || jVal.size()!=1)
        throw std::runtime_error(std::string("Error parsing JSON:")+strVal);
    return jVal[0];
}

UniValue RPCConvertValues(const std::string &strMethod, const std::vector<std::string> &strParams)
{
    UniValue params(UniValue::VARR);

    for (unsigned int idx = 0; idx < strParams.size(); idx++) {
        const std::string& strVal = strParams[idx];

        if (!rpcCvtTable.convert(strMethod, idx)) {
            // insert string value directly
            params.push_back(strVal);
        } else {
            // parse string as JSON, insert bool/number/object/etc. value
            params.push_back(ParseNonRFCJSONValue(strVal));
        }
    }

    return params;
}

UniValue RPCConvertNamedValues(const std::string &strMethod, const std::vector<std::string> &strParams)
{
    UniValue params(UniValue::VOBJ);

    for (const std::string &s: strParams) {
        size_t pos = s.find('=');
        if (pos == std::string::npos) {
            throw(std::runtime_error("No '=' in named argument '"+s+"', this needs to be present for every argument (even if it is empty)"));
        }

        std::string name = s.substr(0, pos);
        std::string value = s.substr(pos+1);

        if (!rpcCvtTable.convert(strMethod, name)) {
            // insert string value directly
            params.pushKV(name, value);
        } else {
            // parse string as JSON, insert bool/number/object/etc. value
            params.pushKV(name, ParseNonRFCJSONValue(value));
        }
    }

    return params;
}
