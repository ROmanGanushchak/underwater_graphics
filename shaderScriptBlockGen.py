if_block_list = []
for i in range(24):
    if_block_list.append(f"if(i == {i}) shadow = texture(shadowMap[{i}], projCoords.xy).r;")
print("\nelse ".join(if_block_list))