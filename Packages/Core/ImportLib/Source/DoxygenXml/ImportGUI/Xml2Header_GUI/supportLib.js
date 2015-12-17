/**
 * ImportLib: Supporting JS functions.
 * Created  on 12/16/2015.
 */
var indentDictionary = {};



function loadXMLDoc(dname)
{
    var xhttp;

    if (xhttpObjMap[dname] !== undefined)
    {
        return xhttpObjMap[dname];
    }

    if (window.XMLHttpRequest)
    {
        xhttp=new XMLHttpRequest();
    }
    else
    {
        xhttp=new ActiveXObject("Microsoft.XMLHTTP");
    }
    xhttp.open("GET",dname,false);
    try
    {
        xhttp.responseType="msxml-document"
    }
    catch(err)
    {

    }
    // Helping IE
    xhttp.send("");
    xhttpObjMap[dname] = xhttp;
    return xhttp;
}

function getXPathData(dname, path)
{
    var xhttpObj=loadXMLDoc(dname);
    var xml=xhttpObj.responseXML;
    var xpathDataStr = [];


    // code for IE
    if (window.ActiveXObject || xhttpObj.responseType=="msxml-document")
    {
        xml.setProperty("SelectionLanguage","XPath");
        nodes=xml.selectNodes(path);
        for (i=0;i<nodes.length;i++)
        {
            //document.write(nodes[i].childNodes[0].nodeValue);
            document.write(nodes[i]);
            document.write("<br>");
            xpathDataStr.push(nodes[i].value);
        }
    }
    // code for Chrome, Firefox, Opera, etc.
    else if (document.implementation && document.implementation.createDocument)
    {
        var nodes=xml.evaluate(path, xml, null, XPathResult.ANY_TYPE, null);
        var result=nodes.iterateNext();

        while (result)
        {
            //document.write("<hr><br><br><b> printing node number in while loop:<br>");
            //document.write(nodes[i].childNodes[0].nodeValue);
            //document.write(result.value);
            xpathDataStr.push(result);

            result=nodes.iterateNext();
        }
    }
    return xpathDataStr;
}

function sortXmlOnDemangledName(first, second)
{
    if (first.attributes.demangled.nodeValue > second.attributes.demangled.nodeValue) {
        return 1;
    }
    if (first.attributes.demangled.nodeValue < second.attributes.demangled.nodeValue) {
        return -1;
    }
    // first must be equal to second
    return 0;
}

function initIndent(maxIndent)
{
    for (i = 0; i < maxIndent; i++)
    {
        strIndent = "";
        for (j = 0; j < i; j++)
            strIndent += " ";

        indentDictionary[i] = strIndent;
    }

}

function getIndent(currIndent)
{
    return indentDictionary[currIndent];
}

function getRandomInt(min, max)
{
    return Math.floor(Math.random() * (max - min)) + min;
}

function copyToClipBoard(resultBox)
{
    var txtAreaResult = document.getElementById(resultBox);
    window.prompt("To copy to clipboard press => Ctrl+C, Enter", txtAreaResult.innerHTML);
}


function filterGlobal () {
    $('#example').DataTable().search(
        $('#global_filter').val(),
        $('#global_regex').prop('checked'),
        $('#global_smart').prop('checked')
    ).draw();
}

function openUrl(urlName, hashTag)
{
    window.open(urlName + "#" + hashTag, "_blank");
}


function appendHash(hashStr)
{
    window.location.hash =hashStr;
    return false;
}