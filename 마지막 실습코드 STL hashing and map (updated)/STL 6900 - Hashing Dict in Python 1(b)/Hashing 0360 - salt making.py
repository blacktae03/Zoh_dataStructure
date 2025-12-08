
import uuid
import hashlib

for w in range(1,11):
    salt = uuid.uuid4().hex
    print( f" {w:2d}, {salt=}" )



