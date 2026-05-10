ExportDelete: command line program, given a registry file .reg specified from command line parameter
write output .reg to delete keys; source code included PellesC

What's new: added -OnlyValue parameter to export delete only for registry which have values.
Usage: ExportDelete input.regfile -OnlyValue\n");
-OnlyValue parameter will export reg delete only if registry has registry key value
Example: ExportDelete registryimport.reg -OnlyValue
The output file will be automatically generated in _delete.reg file

