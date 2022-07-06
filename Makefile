.PHONY: image-armv7 image-amd64 deb-armv7 deb-amd64 \
	clean default
default: deb-amd64;

image: image-armv7

image-push: image-armv7 image-amd64
	docker tag banyan_simulator:v1-armv7 193.169.200.220:5000/banyan_simulator:v1-armv7 && \
		docker push 193.169.200.220:5000/banyan_simulator:v1-armv7 && \
	docker tag banyan_simulator:v1-amd64 193.169.200.220:5000/banyan_simulator:v1-amd64 && \
		docker push 193.169.200.220:5000/banyan_simulator:v1-amd64


image-armv7:
	docker buildx build --platform linux/arm/v7 -f docker/Dockerfile.armv7 -t banyan_simulator:v1-armv7 .

image-amd64:
	docker buildx build --platform linux/amd64 -f docker/Dockerfile.amd64 -t banyan_simulator:v1-amd64 .


deb: deb-armv7

deb-armv7:
	rm -rf build_arm/*.deb; \
	docker pull 193.169.200.220:5000/banyan_build_arm:debian10; \
	docker run -it --rm \
		-v $(PWD):/project \
		-u $$(id -u $(USER)):$$(id -g $(USER)) \
		193.169.200.220:5000/banyan_build_arm:debian10 \
		./build_arm.sh /sysroot $(DEB_CMAKEARGS)

deb-amd64:
	cmake -H. -Bbuild \
		&& cd build \
		&& rm -rf *.deb \
        && make -j $$(cat /proc/cpuinfo | grep processor | wc -l) \
        && cpack

clean:
	rm -rf build; rm -rf build_arm
