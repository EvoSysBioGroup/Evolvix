var ProtoBuf = require('protobufjs');
var fs = require('fs');
var path = require('path');
var builder = ProtoBuf.loadProtoFile(path.join.apply(null, [
  __dirname, '..', '..', 'Libraries', 'Internal_Rep', 'Source',
  'Quest_Message_Files', 'Evolvix_Protobuf_Full.proto'
]));

var questNamespace = 'Evolvix.Internal_Rep.Protobuf.Quest';
var Quest = builder.build(questNamespace);

fs.readFile(path.join(__dirname, 'test.epb'), function (err, fileBuf) {
  var dict = Quest.decode(fileBuf);
  console.log(dict.Simulation[0].Specific.Is.Simulation_Type);
});
